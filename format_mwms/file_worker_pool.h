#ifndef FILE_WORKER_POOL_H
#define FILE_WORKER_POOL_H
#include <iostream>
#include<memory>
#include"tags.h"
#include<optional>
#include<deque>
#include<filesystem>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include<vector>
#include<mutex>
#include<algorithm>
#include<condition_variable>
#include <qdebug.h>
#include <qlogging.h>
#include<QThread>
class file_path_deleter;
class file_worker_pool;

using file_path = std::unique_ptr<mwms::tags::TagId,file_path_deleter>;


struct Waiter {
    std::condition_variable cv;
    bool ready = false;
};

class Waiter_Guard
{
    std::unordered_map<mwms::tags::TagId, std::deque<Waiter*>>& map;
    const mwms::tags::TagId& key;
    Waiter* waiter;
public:
    Waiter_Guard(auto& m,const mwms::tags::TagId& target,Waiter* w)
        : map(m),key(target),waiter(w)
    {
        map[key].push_back(waiter);
    }


    ~Waiter_Guard()
    {
        auto it = map.find(key);
        if (it != map.end()) {
            auto& q = it->second;
            q.erase(std::remove(q.begin(), q.end(), waiter), q.end());
            if (q.empty()) {
                map.erase(it);
            }
        }
    }
};






class file_worker_pool final
{
    file_worker_pool(const file_worker_pool&) = delete;
    file_worker_pool& operator=(file_worker_pool&) = delete;
    file_worker_pool(file_worker_pool&&) noexcept = delete;
    file_worker_pool& operator=( file_worker_pool&&)noexcept = delete;

public:
    ~file_worker_pool() = default;

    std::optional<file_path> try_get_file_object(const mwms::tags::TagId& id_file_name);
    void release(mwms::tags::TagId tag);
    static file_worker_pool &instance(const std::vector<mwms::tags::TagId> &tags);
    inline size_t size()const noexcept{
         return file_deque.size();
    }
private:

  std::deque<mwms::tags::TagId> file_deque;
  std::unordered_map<mwms::tags::TagId,std::deque<Waiter*>> thread_waiter_tagid;
  std::mutex m;
  explicit file_worker_pool(const std::vector<mwms::tags::TagId> &tags);


};

class file_path_deleter
{
public:
    file_worker_pool* pool = nullptr;

    void operator()(mwms::tags::TagId* tag)
    {

        if (tag) {
            if (pool) {
                try {
                    pool->release(*tag);

                } catch (const std::invalid_argument& err) {

                }
            }
            delete tag;
        }
    }

};




#endif // FILE_WORKER_POOL_H
