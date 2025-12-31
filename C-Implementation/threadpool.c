#include "threadpool.h"
#include <sys/stat.h>


/**
* C style constructor for creating a new ThreadPool object
* Parameters:
*     num - Number of threads to create
* Return:
*     ThreadPool_t* - Pointer to the newly created ThreadPool object
*/
ThreadPool_t* ThreadPool_create(unsigned int num){
    ThreadPool_t* tp = malloc(sizeof(*tp));
    tp -> num_threads = num;
    //initialize the lock and cond var here!!
    pthread_mutex_init(&tp->lock, NULL);
    pthread_cond_init(&tp->has_job, NULL);
    pthread_cond_init(&tp->all_done, NULL);

    //initialize my other tp type attr
    //if jobs is a job_queue ptr, then we use -> instead of .
    tp -> jobs.size = 0;
    tp -> jobs.head = NULL;
    tp -> working = 0;
    tp -> threads = malloc(sizeof(pthread_t) * num);

    for(unsigned int i = 0; i < num; i++){
        //pthread_create(&tid, &attr, thread_function, (void*)param);
        pthread_create(&tp -> threads[i], NULL, Thread_run, tp); 
    }

    return tp;
}



/**
* C style destructor to destroy a ThreadPool object
* Parameters:
*     tp - Pointer to the ThreadPool object to be destroyed
*/
void ThreadPool_destroy(ThreadPool_t* tp){
    // Wake all workers so they can exit the loop
    pthread_mutex_lock(&tp->lock);
    for (unsigned i = 0; i < tp->num_threads; ++i) {
        ThreadPool_job_t* job = malloc(sizeof *job);
        job->func = NULL; job->arg = NULL;
        job->next = tp->jobs.head;          // push to queue
        tp->jobs.head = job;
        tp->jobs.size++;
    }
    pthread_cond_broadcast(&tp->has_job);
    pthread_mutex_unlock(&tp->lock);

    for (unsigned i = 0; i < tp->num_threads; i++) {
        pthread_join(tp->threads[i], NULL);
    }

    // free remaining jobs (should be none)
    ThreadPool_job_t* cur = tp->jobs.head;
    while (cur){ ThreadPool_job_t* nxt = cur->next; free(cur); cur = nxt; }

    pthread_mutex_destroy(&tp->lock);
    pthread_cond_destroy(&tp->has_job);
    pthread_cond_destroy(&tp->all_done);
    free(tp->threads);
    free(tp);
}

/**
* Add a job to the ThreadPool's job queue
* Parameters:
*     tp   - Pointer to the ThreadPool object
*     func - Pointer to the function that will be called by the serving thread
*     arg  - Arguments for that function
* Return:
*     true  - On success
*     false - Otherwise
*/

//producer
bool ThreadPool_add_job(ThreadPool_t* tp, thread_func_t func, void* arg){
    
    //linked list insert in the beginning
    //adding it to the job queue head
    ThreadPool_job_t* job = malloc(sizeof(*job));
    job -> func = func;
    job -> arg = arg;
    pthread_mutex_lock(&tp->lock);
    //critical section, where 2 threads can change the head and size at the same time!!
    job -> next = tp -> jobs.head; //point to the current head
    tp -> jobs.head = job;
    tp -> jobs.size++;
    pthread_cond_signal(&tp->has_job); //let the consumer/getter knows: Hey! we have a job!
    pthread_mutex_unlock(&tp->lock);
   
    return true;
}

/**
* Get a job from the job queue of the ThreadPool object
* Parameters:
*     tp - Pointer to the ThreadPool object
* Return:
*     ThreadPool_job_t* - Next job to run
*/
//consumer
ThreadPool_job_t* ThreadPool_get_job(ThreadPool_t* tp){
    
    pthread_mutex_lock(&tp->lock);
    //if the head is NULL, i.e. the queue has nth, we wait
    while((tp ->jobs).head == NULL){
        pthread_cond_wait(&tp -> has_job, & (tp -> lock));
    } 
    
    ThreadPool_job_t* current = (tp->jobs).head; //the header of the jobs queue
    //return NULL if empty
    if(!current){
        pthread_mutex_unlock(&(tp -> lock));
        return NULL;
    }
    tp->jobs.head = current -> next; //head will be the next job. NOTE still FCFS!!!!
    tp->jobs.size-- ; 

    //now a thread is working
    tp->working++;
    
    pthread_mutex_unlock(&(tp->lock));
    return current;
}

/**
* Start routine of each thread in the ThreadPool Object
* In a loop, check the job queue, get a job (if any) and run it
* Parameters:
*     tp - Pointer to the ThreadPool object containing this thread
*/
void* Thread_run(void* arg) {
    ThreadPool_t* tp = (ThreadPool_t*)arg;
    for (;;) {
        ThreadPool_job_t* job = ThreadPool_get_job(tp);
        if (!job) continue;
        if (job->func == NULL) {            // poison pill
            free(job);
            break;
        }

        // Run job WITHOUT holding the pool lock
        job->func(job->arg);
        free(job);

        // Now update pool state under lock
        pthread_mutex_lock(&tp->lock);
        tp->working--;
        if (tp->jobs.head == NULL && tp->working == 0) {
            pthread_cond_signal(&tp->all_done);
        }
        pthread_mutex_unlock(&tp->lock);
    }
    return NULL;
}


/**
* Ensure that all threads are idle and the job queue is empty before returning
* Parameters:
*     tp - Pointer to the ThreadPool object
*/
void ThreadPool_check(ThreadPool_t* tp){
    pthread_mutex_lock(&tp->lock);
    while(tp->jobs.head != NULL || tp->working != 0){
        pthread_cond_wait(&tp->all_done, &tp->lock);
    }
    pthread_mutex_unlock(&tp->lock);
}