package main

import (
    "fmt"
    "os"
    "plugin"
    
    "mapreduce/master"
    "mapreduce/worker"
)

func main() {
    if len(os.Args) < 2 {
        fmt.Fprintf(os.Stderr, "Usage: mapreduce master <inputfiles>... | worker <plugin.so>\n")
        os.Exit(1)
    }

    mode := os.Args[1]

    if mode == "master" {
        if len(os.Args) < 3 {
             fmt.Fprintf(os.Stderr, "Usage: mapreduce master <inputfiles>...\n")
             os.Exit(1)
        }
        m := master.NewMaster(os.Args[2:], 10)
        m.Server()
        // Wait loop
        for !m.Done() {
            // sleep
        }
    } else if mode == "worker" {
        if len(os.Args) < 3 {
             fmt.Fprintf(os.Stderr, "Usage: mapreduce worker <plugin.so>\n")
             os.Exit(1)
        }
        // Load plugin
        p, err := plugin.Open(os.Args[2])
        if err != nil {
            fmt.Fprintf(os.Stderr, "cannot load plugin %s: %v\n", os.Args[2], err)
            os.Exit(1)
        }
        
        xmapf, err := p.Lookup("Map")
        xreducef, err := p.Lookup("Reduce")
        
        mapf := xmapf.(func(string, string) []worker.KeyValue)
        reducef := xreducef.(func(string, []string) string)
        
        w := worker.NewWorker("worker-1")
        w.Run(mapf, reducef)
    } else {
        fmt.Fprintf(os.Stderr, "Invalid mode. Use 'master' or 'worker'\n")
    }
}
