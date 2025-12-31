#include <cstdlib>
//https://www.geeksforgeeks.org/operating-systems/bankers-algorithm-in-operating-system-2/

#define THREAD 3
#define RESOURCES 3

int main(){
    //initializing...
    int threads[THREAD];
    int resources[RESOURCES];
    int request[THREAD][RESOURCES]; //initialize the request matrix
    int available[RESOURCES];
    int max[THREAD][RESOURCES];
    int allocation[THREAD][RESOURCES];
    int need[THREAD][RESOURCES]; //max[i][j] - allocation[i][j]

    //safety check alg initialize
    int work[RESOURCES] = available;
    for()
    int finish[THREAD] =

    for(int i = 0; i < THREAD; i++){
        for(int j = 0; j < RESOURCES; j++){
            if(request[i] <= need[i]){
                //step2
                if(request[i] <= available){
                    //step3
                    available -= request[i];
                    allocation[i] += request[i];
                    need[i]-=request[i]
                } else{
                    threads[i].wait();
                }
            } else{
                fprintf(stderr, "Thread has exceeded its maximum claim\n");
                exit(EXIT_FAILURE);
            }
        }
    }
}

