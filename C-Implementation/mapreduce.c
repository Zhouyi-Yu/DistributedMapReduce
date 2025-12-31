#include "mapreduce.h"
#include "threadpool.h"
#include <sys/stat.h>
#define _FILE_OFFSET_BITS 64
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct KeyVal_pair_t {
    char* key;           // key pointer
    char* value;         // value for that key
    struct KeyVal_pair_t* next;  // pointer to the next pair in the queue
    int partionIndex;
    bool processed;  //processed flag, by default False
    // add other members if needed
} KeyVal_pair_t;

typedef struct KeyVal_pair_queue_t{
    unsigned int size;       // no. pairs in the queue
    KeyVal_pair_t* head;     
    // add other members if needed
} KeyVal_pair_queue_t;

typedef struct Partition_t {
    struct KeyVal_pair_queue_t* keyval_pair_queue;
    struct Partition_t* next;  // pointer to the next pair in the queue
    int partionIndex;
    // add other members if needed
} Partition_t;

typedef struct  Partition_queue_t {
    unsigned int size;       // no. partitions in the queue
    Partition_t* head;     
    // add other members if needed
} Partition_queue_t;

typedef struct {
    const char *name;
    off_t size;  // -1 if stat() failed
} File;

unsigned int num_partition;
Reducer g_reducer;
Mapper g_mapper;
Partition_queue_t* g_partQueue;
int partIndex;
static pthread_mutex_t g_kv_lock = PTHREAD_MUTEX_INITIALIZER;

//compare file sizes
static int cmp_asc_size_then_name(const void *a, const void *b) {
    const File *x = a, *y = b;
    int xbad = (x->size < 0), ybad = (y->size < 0);
    if (xbad != ybad) return xbad - ybad;          // valid files first
    if (x->size != y->size) return (x->size > y->size) ? 1 : -1; // ascending by size
    return strcmp(x->name, y->name);               // tie-break by name
}

KeyVal_pair_t* createPair(char* key, char* value, int partIndex) {
    KeyVal_pair_t* newPair = (KeyVal_pair_t*)malloc(sizeof(*newPair));
    if (newPair == NULL) {
        perror("Failed to allocate memory for new key value pair");
        exit(EXIT_FAILURE);
    }
    newPair -> key = strdup(key);
    newPair -> value = strdup(value);
    newPair->partionIndex = partIndex;
    newPair -> processed = false;
    newPair->next = NULL;
    return newPair;
}

Partition_t* createPartition(KeyVal_pair_queue_t* pairQueue, int partIndex) {
    Partition_t* newPartition = (Partition_t*)malloc(sizeof(Partition_t));
    if (newPartition == NULL) {
        perror("Failed to allocate memory for new partition");
        exit(EXIT_FAILURE);
    }
    newPartition->keyval_pair_queue = pairQueue;
    newPartition->partionIndex = partIndex;

    newPartition->next = NULL;
    return newPartition;
}

Partition_t* findPartition(unsigned int partIndex){
    Partition_t* current = g_partQueue ? g_partQueue->head : NULL;
    //traverse the partition linked list and find the target
    while(current){
        if(current -> partionIndex == (int)partIndex) return current;
        current = current -> next;
    }
    return NULL;
}

static void map_trampoline(void *arg) { g_mapper((char*)arg); }

static Partition_t* get_or_create_partition(unsigned int pidx) {
    // try to find it
    Partition_t* cur = g_partQueue ? g_partQueue->head : NULL;
    while (cur) {
        if (cur->partionIndex == (int)pidx) return cur;
        cur = cur->next;
    }
    // not found: create
    Partition_t* p = malloc(sizeof(*p));
    if (!p) { perror("malloc"); exit(1); }
    p->partionIndex = (int)pidx;
    p->next = g_partQueue->head;

    // make an empty KV queue
    p->keyval_pair_queue = calloc(1, sizeof(*p->keyval_pair_queue)); // head=NULL, size=0
    if (!p->keyval_pair_queue) { perror("calloc"); exit(1); }

    g_partQueue->head = p;
    g_partQueue->size++;
    return p;
}
static void validate_sorted_partitions_or_die(void) {
    for (Partition_t *p = g_partQueue ? g_partQueue->head : NULL; p; p = p->next) {
        KeyVal_pair_t *a = p->keyval_pair_queue ? p->keyval_pair_queue->head : NULL;
        for (KeyVal_pair_t *b = a ? a->next : NULL; b; a = b, b = b->next) {
            if (strcmp(a->key, b->key) > 0) {
                fprintf(stderr,
                        "[error] partition %d not sorted: '%s' > '%s'\n",
                        p->partionIndex, a->key, b->key);
                abort();
            }
        }
    }
}


// library functions that must be implemented

/**
* Run the MapReduce framework
* Parameters:
*     file_count   - Number of files (i.e. input splits)
*     file_names   - Array of filenames
*     mapper       - Function pointer to the map function
*     reducer      - Function pointer to the reduce function
*     num_workers  - Number of threads in the thread pool
*     num_parts    - Number of partitions to be created
*/
void MR_Run(unsigned int file_count, char* file_names[],
            Mapper mapper, Reducer reducer,
            unsigned int num_workers, unsigned int num_parts){
                num_partition = num_parts;
                g_reducer = reducer;
                g_mapper = mapper;
                g_partQueue = calloc(1, sizeof(*g_partQueue)); // size=0, head=NULL

                ThreadPool_t* tp = ThreadPool_create(num_workers); //create a pool with no of worker thread
                //now we can use sjf, note we're submitting jobs to the HEAD of the linkedList
                //we have an array of filenames, thats our arg
                File* files = malloc((size_t)file_count * sizeof *files);
                //assigning files
                for(unsigned int i = 0; i < file_count; i++){
                    struct stat st;
                    files[i].name = file_names[i];
                    files[i].size = (stat(files[i].name, &st) == 0) ? st.st_size : -1; 
                }
                qsort(files, (size_t)file_count, sizeof *files, cmp_asc_size_then_name);
                // after qsort(..., cmp_asc_size_then_name);
                for (int i = (int)file_count - 1; i >= 0; --i) {   // largest -> smallest
                    char *fname = strdup(files[i].name);           // keep -Wall happy
                    if (!fname) { perror("strdup"); exit(1); }
                    ThreadPool_add_job(tp, map_trampoline, fname);
                }


                ThreadPool_check(tp); //wait until all jobs are done.
                validate_sorted_partitions_or_die(); // prove ascending order
                
                //we want to add reduce jobs in the job queue
            
                for(unsigned int i = 0; i < num_partition; i++){
                    unsigned int* arg = malloc(sizeof(*arg));
                    *arg = i;
                    ThreadPool_add_job(tp, MR_Reduce, arg); //so the shortest job will be in the head of the queue, sjf!
                }

                ThreadPool_check(tp); //wait until all jobs are done and idle
                ThreadPool_destroy(tp);
            }

/**
* Write a specific map output, a <key, value> pair, to a partition
* Parameters:
*     key           - Key of the output
*     value         - Value of the output
*/

void MR_Emit(char* key, char* value) {
    pthread_mutex_lock(&g_kv_lock);
    unsigned int pidx = MR_Partitioner(key, num_partition);
    Partition_t* part = get_or_create_partition(pidx);
    KeyVal_pair_queue_t* q = part->keyval_pair_queue;

    KeyVal_pair_t* node = createPair(key, value, (int)pidx);

    if (!q->head || strcmp(node->key, q->head->key) < 0) {
        node->next = q->head;
        q->head = node;
        q->size++;
        pthread_mutex_unlock(&g_kv_lock);
        return;
    }
    KeyVal_pair_t* cur = q->head;
    while (cur->next && strcmp(node->key, cur->next->key) > 0) cur = cur->next;
    node->next = cur->next;
    cur->next = node;
    q->size++;
    pthread_mutex_unlock(&g_kv_lock);
}


/**
* Hash a mapper's output to determine the partition that will hold it
* Parameters:
*     key           - Key of a specific map output
*     num_partitions- Total number of partitions
* Return:
*     unsigned int  - Index of the partition
*/
unsigned int MR_Partitioner(char *key, unsigned int num_partitions) {
    unsigned long hash = 5381;
    int c;
    while ((c = *key++) != '\0')
    hash = ((hash << 5) + hash) + c; // hash * 33 + c
    return hash % num_partitions; 
}

/**
* Run the reducer callback function for each <key, (list of values)>
* retrieved from a partition
* Parameters:
*     threadarg     - Pointer to a hidden args object
*/
void MR_Reduce(void* threadarg){
    //threadarg = a partion index
    unsigned int actualArg = *(unsigned int*)threadarg;
    free(threadarg);

    Partition_t* target = findPartition(actualArg);
    if(!target) return;

    KeyVal_pair_queue_t* q = target->keyval_pair_queue;
    for (KeyVal_pair_t* p = q ? q->head : NULL; p; p = p->next) {
        if (!p->processed) {
            // mark all values for this key via MR_GetNext inside reducer
            g_reducer(p->key, actualArg);
        }
    }

}

/**
* Get the next value of the given key in the partition
* Parameters:
*     key           - Key of the values being reduced
*     partition_idx - Index of the partition containing this key
* Return:
*     char *        - Value of the next <key, value> pair if its key is the current key
*     NULL          - Otherwise
*/
char* MR_GetNext(char* key, unsigned int partition_idx){
    //threadarg = a partion index
    Partition_t* target = findPartition(partition_idx);
    if(!target) return NULL;

    for(KeyVal_pair_t* pair = target->keyval_pair_queue -> head; pair; pair = pair -> next){
        if(!pair->processed && strcmp(pair->key, key) == 0){
            //if pair has not be processed and pair key is the key
            pair->processed = true;
            return strdup(pair->value); //return the value of an unprocessed key
        }
    }
    return NULL;
}

