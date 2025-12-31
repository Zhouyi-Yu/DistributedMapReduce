[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/Mcz8uPUP)
# - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
# Name : Zhouyi Yu
# SID : 1772739
# CCID : zhouyi1
# - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

 <!-- plain text document, called README.md (use this exact name), that contains a header (see below), 
 
 lists the synchronization primitives that you used in each library, 
 
 describes how partitions are implemented, and

elaborates on how your implementation was tested, 
e.g. using different numbers of input files, partitions, and
worker threads. 

In particular, measure the running time of the wordcount program as the number of worker threads increases (for a fixed number of input files and partitions) and discuss why the reduction in running time becomes limited (if any) beyond a certain number of threads.


Make sure you cite all sources that you used in this file. You may use a markup language, such as Markdown,
to format this plain text file -->


Add:
typedef struct KeyVal_pair_t {
    char* key;           // key pointer
    char* value;         // value for that key
    struct KeyVal_pair_t* next;  // pointer to the next pair in the queue
    int partionIndex;
    // add other members if needed
} KeyVal_pair_t;

typedef struct {
    unsigned int size;       // no. pairs in the queue
    KeyVal_pair_t* head;     // pointer to the first (shortest) job
    // add other members if needed
} KeyVal_pair_queue_t;
To my mapreduce.h for have a linked list of key value pair such that we can keep track on partion Index info. 

pthread_mutex_t lock; to ThreadPool_t in threadpool.h


In threadpoo.h:
added lock of the threadpool struct , has_job, all_done condtional variables synchronization primitives.
added int of working to track the number of working threads inside pool.
I changed my ThreadPool_run signature in threadpool.h
i.e.
void* Thread_run(ThreadPool_t* tp); --> void* Thread_run(void* arg); 
in order to make there's type conflicts warning in pthread_create() which only take void* type arg.

in my mapreduce.c, I made a linked list of partition and key_value pair, as well as their queues, i.e.:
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

This similar structure to the ThreadPool and Job_Queue and Job relationship allows be keep track of them. 
Partition Queue has Partitions which has a KeyValue Pair Queue, and that KeyValue Pair Queue is a list of KeyValue Pair. The first key of each partition is used to assign them in the right ASCII order.

I tested my implementation using the distwc.c and my makefile. 
I don't want to make it too complicated, so I make a backup of the original distwc and manipulating different values in it.
After solved all syntax errors and semantic faults. I ran it with the testcases folder.
so:
make clean && make
./wordcount ./testcase/*

and that returns me 9 result text files that represent each partitions values.
Which are in ASCII order

In my makefile, I already include valgrind, and no warning means ther's no memory leak.

In order to test my SJF policy has actually been implemented as I thought, I put clock in my distwcTest.c so I can see how long they have run.
It was not smart because the number of threads and the policy doesnt affect the time that significantly, really depends on the hardware factors.

I implement a filestat.c to check how to use stat and if it actually sort my array in the way I want.
And it does, so I implement the same logic in to my file.

I tested by changing the number of threads and different numbers of partitions, they all run normally. 
As I said, I implemented clock and test how long does it take to run through the distwc.c's main function. And:
1 thread: 9.898236s
2 threads: 10.337s
3 threads: 10.26s
4 threads: 10.21s
5 threads: 10.54s
10 threads: 10.65s
100 threads: 11s
1000 threads: 11.06s
1000000 threads: Unexpected Error

ANSWER:
So if the processor is single core, then increasing the thread will only increase overhead of creating them. 
As well as for the multi-core system(say, 4 cores), 
when the number of threads goes beyond 4, 
then the rest is merely overhead to create and destroy 
them because the hardware can only run 4 threads at a time.

Sources:
https://www.youtube.com/watch?v=_n2hE2gyPxU
https://man7.org/linux/man-pages/man2/stat.2.html
https://makefiletutorial.com/



