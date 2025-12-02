#ifndef BLOCKQ_H
#define BLOCKQ_H

#include <pthread.h>
#include <malloc.h>
typedef int E;
const int N = 100;

typedef struct {
    E data[N];
    int front;
    int rear;
    int size;

    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} BlockQ;

BlockQ* blockq_create() {
    BlockQ* q = (BlockQ*)malloc(sizeof(BlockQ));
    q->front = 0;
    q->rear = 0;
    q->size = 0;
    pthread_mutex_init(&q->mutex, nullptr);
    pthread_cond_init(&q->not_empty, nullptr);
    pthread_cond_init(&q->not_full, nullptr);
    return q;
}
void blockq_destroy(BlockQ* q) {
    pthread_mutex_destroy(&q->mutex);
    pthread_cond_destroy(&q->not_empty);
    pthread_cond_destroy(&q->not_full);
    free(q);
}
void blockq_push(BlockQ* q, E item) {
    pthread_mutex_lock(&q->mutex);
    while (q->size == N) {
        // 释放锁和阻塞作为原子操作,防止释放锁还未阻塞时有其他线程唤醒
        pthread_cond_wait(&q->not_full, &q->mutex);
    }
    q->data[q->rear] = item;
    q->rear = (q->rear + 1) % N;
    q->size++;
    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->mutex);
}
E blockq_pop(BlockQ* q) {
    pthread_mutex_lock(&q->mutex);
    while (q->size == 0) {
        pthread_cond_wait(&q->not_empty, &q->mutex);
    }
    E val = q->data[q->front];
    q->front = (q->front + 1) % N;
    q->size--;
    pthread_cond_signal(&q->not_full);
    pthread_mutex_unlock(&q->mutex);
    return val;
}
bool blockq_is_empty(BlockQ* q) {
    pthread_mutex_lock(&q->mutex);
    int size = q->size;
    pthread_mutex_unlock(&q->mutex);
    return size == 0;
}
bool blockq_is_full(BlockQ* q) {
    pthread_mutex_lock(&q->mutex);
    int size = q->size;
    pthread_mutex_unlock(&q->mutex);
    return size == N;
}


#endif