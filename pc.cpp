#include "include/blockq.h"
#include "unistd.h"
using namespace std;


typedef struct {
    BlockQ* q;
    pthread_t *threads;
    int num;
}Thread_pool;

void* start_routine(void* arg) {
    Thread_pool* p = (Thread_pool*)arg;
    BlockQ* q = p->q;
    while (true) {
        E task = blockq_pop(q);
        if (task == -1) {
            break;
        }
        // 执行任务
        printf("Thread %lu is processing task %d\n", pthread_self(), task);
        sleep(2);
        printf("Thread %lu finished task %d\n", pthread_self(), task);
    }
    return NULL;
}

Thread_pool* thread_pool_create(int n) {
    Thread_pool *p = (Thread_pool *)malloc(sizeof(Thread_pool));
    p->q = blockq_create();
    p->threads = (pthread_t *)malloc(sizeof(pthread_t) * n);
    p->num = n;
    for (int i = 0; i < n; i++) { 
        pthread_create(&p->threads[i], NULL, start_routine, p);
    } 
    return p;
}

void thread_pool_destroy(Thread_pool* p) {
    for (int i = 0; i < p->num; i++) {
        blockq_push(p->q, -1); // 发送终止信号
    }
    for (int i = 0; i < p->num; i++) {
        pthread_join(p->threads[i], NULL);
    }
    free(p->threads);
    blockq_destroy(p->q);
    free(p);
}

int main() {
    Thread_pool* pool = thread_pool_create(3);

    for (int i = 0; i < 10; i++) {
        blockq_push(pool->q, i);
    }
    thread_pool_destroy(pool);
    return 0;
}
