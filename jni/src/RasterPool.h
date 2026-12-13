#pragma once
#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <pthread.h>
#include <thread>
#ifdef __ANDROID__
#include <sched.h>
#endif

namespace cpu {
inline int availableCpus() {
#ifdef __ANDROID__
    cpu_set_t mask;
    CPU_ZERO(&mask);
    if (sched_getaffinity(0, sizeof(mask), &mask) == 0)
        return std::max(1, int(CPU_COUNT(&mask)));
#endif
    return std::max(1, int(std::thread::hardware_concurrency()));
}

// Single producer. The calling thread also takes work, including the last band.
class RasterPool {
    pthread_t workers[7]{};
    int count = 0, pending = 0;
    unsigned generation = 0;
    bool stopping = false;
    std::mutex mutex;
    std::condition_variable ready, done;
    std::atomic<int> next{0};
    int end = 0, step = 0;
    std::function<void(int,int)> draw;

    void consume() {
        for (;;) {
            int y = next.fetch_add(step, std::memory_order_relaxed);
            if (y >= end) return;
            draw(y, std::min(end,y+step));
        }
    }
    void loop() {
        unsigned seen = 0;
        std::unique_lock<std::mutex> lock(mutex);
        for (;;) {
            ready.wait(lock,[&]{ return stopping || generation != seen; });
            if (stopping) return;
            seen = generation;
            lock.unlock();
            consume();
            lock.lock();
            if (--pending == 0) done.notify_one();
        }
    }
public:
    const int available = availableCpus();
    RasterPool() {
        while (count < std::min(7, available-1)) {
            if (pthread_create(&workers[count], nullptr, [](void *self)->void* {
                static_cast<RasterPool*>(self)->loop();
                return nullptr;
            },this)) break;
            ++count;
        }
    }
    ~RasterPool() {
        {
            std::lock_guard<std::mutex> lock(mutex);
            stopping = true;
        }
        ready.notify_all();
        for (int i=0;i<count;++i) pthread_join(workers[i],nullptr);
    }
    int threads() const { return count+1; }

    template<class Fn>
    void render(int top,int bottom,int width,bool callbacks,Fn fn) {
        int height = bottom-top;
        if (!count || callbacks || height < 64 || width*height < 65536) {
            fn(top,bottom);
            return;
        }
        std::unique_lock<std::mutex> lock(mutex);
        next = top;
        end = bottom;
        step = std::max(32,(height+threads()*2-1)/(threads()*2));
        draw = fn;
        pending = count;
        ++generation;
        lock.unlock();
        ready.notify_all();
        consume();
        lock.lock();
        done.wait(lock,[&]{ return pending == 0; });
        draw = nullptr;
    }
};
}
