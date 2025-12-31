#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_ITEMS 5
#define BUFFER_SIZE 5
#define NUM_THREADS 2 //number of producer threads / number of consumer threads (NUM_OF_THREADS = 2 means 2 producers and 2 consumers)

//We can share these variables because we are using threads
//protected from shared access with the mutex
int buffer[BUFFER_SIZE];
int buffer_count = 0;
int buffer_next_in = 0;
int buffer_next_out = 0;

//Synchronization 
//These are also shared
pthread_mutex_t mutex;
pthread_cond_t not_full; //for producers waiting until buffer is not full
pthread_cond_t not_empty; //for consuners waiting until buffer is not empty


void* producer(void *arg){
    int id = *(int*)arg;

    for (int i = 0; i < NUM_ITEMS; i++){
        //acquire lock
        pthread_mutex_lock(&mutex);

        //wait until buffer is not empty
        while (buffer_count == BUFFER_SIZE){
            pthread_cond_wait(&not_full, &mutex);
        }
        //if we make it through, then buffer is not empty
        //we hold the lock, so we have exclusive access to the buffer at this time
        
        //insert items into buffer
        int item = id * 10 + i; // first digit identifies the producer
        buffer[buffer_next_in] = item;
        buffer_next_in = (buffer_next_in + 1) % BUFFER_SIZE; // buffer_size is 5, remainder will always be 0 if buffer_next_out < 5?
        buffer_count++;

        printf("Producer %d put %d into buffer. Buffer now contains %d items. \n", id, item, buffer_count);

        //tell a consumer that there's an item in the buffer
        //this will wake up a sleeping consumer if there is one
        pthread_cond_signal(&not_empty); 

        //give up the lock
        pthread_mutex_unlock(&mutex);

        //random sleep to situmulate work
        unsigned int seed = id;
        usleep(rand_r(&seed) % 200000);
    }
    return NULL;
}

void* consumer(void *arg){
    int id = *(int*)arg;

   while(1){

        //acquire lock
        pthread_mutex_lock(&mutex);

        //wait until buffer is not empty
        while (buffer_count == 0){
            pthread_cond_wait(&not_empty, &mutex);
        }
        //if we make it through, then buffer is not empty
        //we hold the lock, so we have exclusive access to the buffer at this time
        
        //take item from the buffer
        int item = buffer[buffer_next_out];
        buffer_next_out = (buffer_next_out + 1) % BUFFER_SIZE; // buffer_size is 5, remainder will always be 0 if buffer_next_out < 5?
        buffer_count--;

        printf("Consumer %d took %d into buffer. Buffer now contains %d items. \n", id, item, buffer_count);

        //tell a producer that there's a space in the buffer
        //this will wake up a sleeping producer if there is one
        pthread_cond_signal(&not_full); 

        //give up the lock
        pthread_mutex_unlock(&mutex);

        //random sleep to situmulate work
        unsigned int seed = id;
        usleep(rand_r(&seed) % 200000);
    }

    return NULL;
}
int main(){
    //initialize the synchronization primitives
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&not_full, NULL);
    pthread_cond_init(&not_empty, NULL);

    pthread_t producers[NUM_THREADS];
    pthread_t consumers[NUM_THREADS];
    int ids[NUM_THREADS];
    
    //create the thread
    for(int i = 0; i < NUM_THREADS; i++){
        ids[i] = i + 1;
        pthread_create(&producers[i], NULL, producer, &ids[i]);
        pthread_create(&consumers[i], NULL, consumer, &ids[i]);
    }
    //wait for producers to finish
    for(int i = 0; i < NUM_THREADS; i++){
        pthread_join(producers[i], NULL);
    }
    //give the consumer some time and then cancel them
    sleep(3);
    for (int i = 0; i< NUM_THREADS; i++){
        pthread_cancel(consumers[i]);
    }

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);

    return 0;

}