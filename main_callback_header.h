#ifndef MAIN_CALLBACK_HEADER_H
#define MAIN_CALLBACK_HEADER_H
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <thread>



class Dispather
{
public:
    Dispather() : this_thread_id(std::this_thread::get_id()) {}

    std::thread::id getThreadId() const { return this_thread_id; }


    //template<typename... Args>
    void post_another_thread_function(std::function<void()>&& function)
    {

        {
            std::lock_guard<std::mutex> lg{mtx};
            tasks.push(std::move(function));
        }
        cv.notify_one();


    }


    void exec_procces()
    {
        while(isRun.load())
        {
            std::function<void()> task;
            {
                std::unique_lock<std::mutex> ul{mtx};


            cv.wait(ul,[this](){
                return !tasks.empty() || isRun.load();
            });

            if (!isRun || tasks.empty())
                break;
            }

            task = std::move(tasks.front());
            tasks.pop();

            if(task)
                task();

        }
    }

void stop()
{
    if(isRun.load()){
        isRun.store(false);
    }

    cv.notify_all();
}

private:
    std::queue<std::function<void()>> tasks;
    std::mutex mtx;
    std::thread::id this_thread_id;
    std::condition_variable cv;
   std::atomic<bool> isRun = true;
};

template<typename ...Args>
class main_callback_header
{

    struct slot
    {
        std::function<void(Args...)> c_slot;
        Dispather* c_dispather = nullptr;

    };

    std::mutex mtx;
    std::vector<slot> c_slots;
public:

    void connect_slot(std::function<void(Args...)>&& calleble_object)
    {
        std::lock_guard<std::mutex> lg{mtx};
        c_slots.push_back(slot{std::move(calleble_object)});

    }

    void emit_signal(const Args&... args)
    {
        std::vector<slot> local_slots;
        {
            std::lock_guard<std::mutex> lg{mtx};
            local_slots = c_slots;
        }

        for(slot& c : local_slots)
        {
            if(c.c_dispather == nullptr || c.c_dispather->getThreadId() == std::this_thread::get_id()){
                c.c_slot(args...);
            }else if(c.c_dispather && c.c_dispather->getThreadId() != std::this_thread::get_id())
            {
                c.c_dispather->post_another_thread_function(std::move(c.c_slot));
            }
        }

    }


private:

};

#endif // MAIN_CALLBACK_HEADER_H
