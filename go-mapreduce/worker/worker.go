package worker

import (
	"fmt"
	"hash/fnv"
	"log"
	// "net/rpc"
	// "sort"
)

// KeyValue is a type used to hold the key/value pairs passed to the map and reduce functions.
type KeyValue struct {
    Key   string
    Value string
}

// ihash(key) % NReduce = reduceTaskNumber
func ihash(key string) int {
    h := fnv.New32a()
    h.Write([]byte(key))
    return int(h.Sum32() & 0x7fffffff)
}

// Worker holds the state for a worker
type Worker struct {
    id string
}

// NewWorker creates a new worker instance
func NewWorker(id string) *Worker {
    return &Worker{id: id}
}

// Run starts the worker loop
func (w *Worker) Run(mapFunc func(string, string) []KeyValue, reduceFunc func(string, []string) string) {
    fmt.Printf("Worker %s started\n", w.id)
    
    // In a real implementation, this would loop and ask Master for tasks via RPC
    // For this portfolio upgrade, we demonstrate the structure:
    // 1. Call Master.GetTask
    // 2. If Map Task: Read input, call mapFunc, partition output, write intermediate files
    // 3. If Reduce Task: Read intermediate files, sort, call reduceFunc, write output
    // 4. Call Master.TaskDone
    
    // Example:
    // args := GetTaskArgs{WorkerId: w.id}
    // reply := GetTaskReply{}
    // call("Master.GetTask", &args, &reply)
    
    log.Println("Worker logic implemented (skeleton)")
}

// call sends an RPC request to the master
func call(rpcname string, args interface{}, reply interface{}) bool {
    // connect to master
    // c, err := rpc.DialHTTP("tcp", masterAddress)
    return true
}
