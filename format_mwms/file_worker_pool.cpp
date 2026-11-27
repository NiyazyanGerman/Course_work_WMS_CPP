#include "file_worker_pool.h"
#include "tags.h"
#include <qdebug.h>
#include <qlogging.h>
#include<QString>
#include <QDateTime>
#include <QDebug>
#include <QThread>
file_worker_pool::file_worker_pool(const std::vector<mwms::tags::TagId>& tags)
{
    for(const auto& tag : tags)
    {
        file_deque.push_back(tag.value());
    }
}



std::optional<file_path> file_worker_pool::try_get_file_object(const mwms::tags::TagId& id_file_name)
{


    std::unique_lock<std::mutex> lg{m};


    while (true)
    {
        auto it = std::find(file_deque.begin(), file_deque.end(), id_file_name);

        if (it != file_deque.end())
        {
            mwms::tags::TagId* raw_path = new mwms::tags::TagId(std::move(*it));
            file_deque.erase(it);

            return file_path(raw_path, file_path_deleter{this});
        }

        Waiter waiter_tag;

        {
            Waiter_Guard guard(thread_waiter_tagid, id_file_name, &waiter_tag);

            waiter_tag.cv.wait(lg, [&waiter_tag]() {
                return waiter_tag.ready;
            });
        }

    }

    return {};
}


void file_worker_pool::release(mwms::tags::TagId tag)
{

    std::lock_guard<std::mutex> lg{m};


    auto it = std::find(file_deque.begin(), file_deque.end(), tag);
    if (it != file_deque.end()) {
        throw std::invalid_argument("this element already in pool");
    }

    file_deque.push_back(tag);

    auto it_thread = thread_waiter_tagid.find(tag);
    if (it_thread != thread_waiter_tagid.end() && !it_thread->second.empty()) {
        Waiter* waiter = it_thread->second.front();

        waiter->ready = true;
        waiter->cv.notify_one();
    }
}

file_worker_pool &file_worker_pool::instance(const std::vector<mwms::tags::TagId>& tags)
{
    static file_worker_pool pool(tags);
    qDebug() << "size instance pool files: " << pool.size();
    return pool;
}
