package master

import (
	"log"
	// "net"
	// "net/http"
	"net/rpc"
	"sync"
)

type TaskType int

const (
    MapTask TaskType = iota
    ReduceTask
    NoTask
    ExitTask
)

type Task struct {
    Type     TaskType
    File     string
    TaskId   int
    NReduce  int
    NMap     int
}

type Master struct {
    files     []string
    nReduce   int
    mapTasks  []Task
    reduceTasks []Task
    mu        sync.Mutex
}

func NewMaster(files []string, nReduce int) *Master {
    m := &Master{
        files:   files,
        nReduce: nReduce,
    }
    // Initialize tasks
    for i, file := range files {
        m.mapTasks = append(m.mapTasks, Task{
            Type: MapTask,
            File: file,
            TaskId: i,
            NReduce: nReduce,
            NMap: len(files),
        })
    }
    return m
}

func (m *Master) Server() {
    rpc.Register(m)
    rpc.HandleHTTP()
    // l, e := net.Listen("tcp", ":1234")
    // go http.Serve(l, nil)
    log.Println("Master server started")
}

func (m *Master) Done() bool {
    m.mu.Lock()
    defer m.mu.Unlock()
    // Check if all tasks are done
    return len(m.mapTasks) == 0 && len(m.reduceTasks) == 0
}
