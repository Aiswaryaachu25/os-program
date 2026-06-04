#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

typedef struct {
    sem_t lock;
    sem_t writelock;
    int readers;
} rwlock_t;

rwlock_t rw;
int shared_data = 0;

void rwlock_init(rwlock_t *rw) {
    rw->readers = 0;
    sem_init(&rw->lock, 0, 1);
    sem_init(&rw->writelock, 0, 1);
}

void rwlock_acquire_readlock(rwlock_t *rw) {
    sem_wait(&rw->lock);

    rw->readers++;

    if (rw->readers == 1)
        sem_wait(&rw->writelock);

    sem_post(&rw->lock);
}

void rwlock_release_readlock(rwlock_t *rw) {
    sem_wait(&rw->lock);

    rw->readers--;

    if (rw->readers == 0)
        sem_post(&rw->writelock);

    sem_post(&rw->lock);
}

void rwlock_acquire_writelock(rwlock_t *rw) {
    sem_wait(&rw->writelock);
}

void rwlock_release_writelock(rwlock_t *rw) {
    sem_post(&rw->writelock);
}

void *reader(void *arg) {
    int id = *(int *)arg;

    rwlock_acquire_readlock(&rw);

    printf("Reader %d: read shared_data = %d\n", id, shared_data);

    sleep(1);

    rwlock_release_readlock(&rw);

    return NULL;
}

void *writer(void *arg) {
    int id = *(int *)arg;

    rwlock_acquire_writelock(&rw);

    shared_data++;

    printf("Writer %d: updated shared_data to %d\n", id, shared_data);

    sleep(1);

    rwlock_release_writelock(&rw);

    return NULL;
}

int main() {
    int num_readers, num_writers;

    printf("Enter number of reader threads: ");
    scanf("%d", &num_readers);

    printf("Enter number of writer threads: ");
    scanf("%d", &num_writers);

    pthread_t r[num_readers], w[num_writers];

    int r_id[num_readers], w_id[num_writers];

    rwlock_init(&rw);

    // Create reader threads
    for (int i = 0; i < num_readers; i++) {
        r_id[i] = i + 1;
        pthread_create(&r[i], NULL, reader, &r_id[i]);
    }

    // Create writer threads
    for (int i = 0; i < num_writers; i++) {
        w_id[i] = i + 1;
        pthread_create(&w[i], NULL, writer, &w_id[i]);
    }

    // Join reader threads
    for (int i = 0; i < num_readers; i++) {
        pthread_join(r[i], NULL);
    }

    // Join writer threads
    for (int i = 0; i < num_writers; i++) {
        pthread_join(w[i], NULL);
    }

    return 0;
}