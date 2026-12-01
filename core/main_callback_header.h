#ifndef MAIN_CALLBACK_HEADER_H
#define MAIN_CALLBACK_HEADER_H
#include <condition_variable>
#include <functional>
#include <mutex>
#include <qdebug.h>
#include <qlogging.h>
#include <queue>
#include <thread>
#include<tuple>
#include<atomic>
#include<ranges>

// BETA
enum class TYPE_CONNECTION : std::uint16_t
{
    AUTO = 0xA,
    DIRECT= 0xB,
    SSC = 0xC,
    UNIQUE = 0xD,
};
// END BETA

class m_sender : public std::enable_shared_from_this<m_sender>
{
public:

    m_sender();
    m_sender(const m_sender&) = delete;
    m_sender& operator=(const m_sender&) = delete;

    std::thread::id get_thread_id() const noexcept
    {
        return this_thread_id.load();
    }

    void post_another_thread_function(std::function<void()>&& function);

    void exec_procces();

    void stop();

    ~m_sender();

    std::shared_ptr<m_sender> get_object();

    std::shared_ptr<const m_sender> get_object() const;

private:
    inline static thread_local bool has_sender_in_this_thread = false;
    std::queue<std::function<void()>> tasks;
    std::mutex mtx;
    std::atomic<std::thread::id> this_thread_id;
    std::condition_variable cv;
    std::atomic<bool> isRun = true;
    std::thread worker;
};

template<typename ...Args>
class m_signal
{
    struct slot;

    std::mutex mtx;
    std::vector<slot> c_slots;
    using conn_id = uint32_t;
    conn_id last_id = 0;

    struct slot
    {
        std::function<void(Args...)> c_slot;
        m_sender* c_dispather = nullptr;
        conn_id id_slot;
    };


public:

    [[nodiscard]] conn_id connect_slot(std::function<void(Args...)>&& calleble_object,m_sender* current_thread)
    {
        std::lock_guard<std::mutex> lg{mtx};
        conn_id id = ++last_id;
        c_slots.push_back(slot{std::move(calleble_object),current_thread,last_id});
        return id;
    }

    void disconnect(const conn_id ConnectionID)
    {
        std::lock_guard<std::mutex> lg{mtx};

        std::erase_if(c_slots,[ConnectionID](const slot& e){
            return e.id_slot == ConnectionID;
        });

    }

    void emit_signal(const Args&... args)
    {
        std::vector<slot> local_slots;
        {
            std::lock_guard<std::mutex> lg{mtx};
            local_slots = c_slots;
        }

        qDebug() << local_slots.size() << "size tasks signal";
        for(slot& c : local_slots)
        {
            if(c.c_dispather->get_thread_id() == std::this_thread::get_id()){

                qDebug() <<"CT";
                c.c_slot(args...);

            }else if(c.c_dispather && c.c_dispather->get_thread_id() != std::this_thread::get_id())
            {

                qDebug() <<"CA";
                c.c_dispather->post_another_thread_function(
                    [s = std::move(c.c_slot),tup = std::make_tuple(args...)]() mutable{
                        std::apply(std::move(s),std::move(tup));
                    });

            }
        }

    }


};

#endif // MAIN_CALLBACK_HEADER_H
