#include "main_callback_header.h"

//main_callback_header::main_callback_header() {}

m_sender::m_sender() : this_thread_id(std::this_thread::get_id()) {
    assert(!has_sender_in_this_thread && "Duplicate  current sender in thread");
    has_sender_in_this_thread = true;

    worker = std::thread([this]() { exec_procces(); });
}

void m_sender::post_another_thread_function(std::function<void ()> &&function)
{

    {
        std::lock_guard<std::mutex> lg{mtx};
        tasks.push(std::move(function));

    }
    cv.notify_one();


}

void m_sender::exec_procces()
{

    std::queue<std::function<void()>> local_tasks;

    qDebug() << local_tasks.size() << "size tasks sender";
    while(isRun.load())
    {
        {
            std::unique_lock<std::mutex> ul{mtx};


            cv.wait(ul,[this](){
                return !tasks.empty() || !isRun.load();
            });

            if (!isRun.load() && tasks.empty())
                break;

            std::swap(tasks,local_tasks);

        }

        while (!local_tasks.empty()) {
            if (local_tasks.front()) {
                local_tasks.front()();
            }
            local_tasks.pop();
        }
    }


}

void m_sender::stop() {

    {
        std::lock_guard<std::mutex> lg{mtx};
        isRun = false;
    }
    cv.notify_all();
}

m_sender::~m_sender()
{

    stop();
    if (worker.joinable())
        worker.join();
    has_sender_in_this_thread = false;
}

std::shared_ptr<m_sender> m_sender::get_object() {
    if (std::this_thread::get_id() == this_thread_id) {
        return shared_from_this();
    }
    assert(false && "this thread non sender");
    return nullptr;
}

std::shared_ptr<const m_sender> m_sender::get_object() const {
    if (std::this_thread::get_id() == this_thread_id) {
        return shared_from_this();
    }
    assert(false && "this thread non sender");
    return nullptr;
}


