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

class file_path_deleter;

using file_path = std::unique_ptr<mwms::tags::TagId,file_path_deleter>;


struct Waiter {
    std::condition_variable cv;
    bool ready = false;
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

private:

  std::deque<mwms::tags::TagId> file_deque;
 // std::unordered_set<mwms::tags::TagId> active_tagid;
  std::unordered_map<mwms::tags::TagId,std::queue<Waiter*>> thread_waiter_tagid;

  std::mutex m;
  explicit file_worker_pool(const std::vector<mwms::tags::TagId> &tags);


};

class file_path_deleter
{
public:
    file_worker_pool* pool = nullptr;

    void operator()(mwms::tags::TagId* tag)
    {
        if(tag){
            if(pool)
            {
                try {
                    pool->release(*tag);
                } catch (const std::invalid_argument& err) {
                    std::cout<< err.what();
                }
            }
            delete tag;

        }
    }

};




#endif // FILE_WORKER_POOL_H
