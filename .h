typedef struct KeyVal_pair_t {
    char* key;           // key pointer
    char* value;         // value for that key
    struct KeyVal_pair_t* next;  // pointer to the next pair in the queue
    int partionIndex;
    bool processed;  //processed flag, by default False
    // add other members if needed
} KeyVal_pair_t;

typedef struct {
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

typedef struct {
    unsigned int size;       // no. partitions in the queue
    Partition_t* head;     
    // add other members if needed
} Partition_queue_t;
