#ifndef FILE_WORKER_POOL_H
#define FILE_WORKER_POOL_H
#include<memory>
#include"tags.h"
#include<optional>
#include<fstream>
#include <vector>
#include<deque>
#include<filesystem>
#include<algorithm>
#include<mutex>

class file_worker_pool final
{
    file_worker_pool(const file_worker_pool&) = delete;
    file_worker_pool& operator=(file_worker_pool&) = delete;
    file_worker_pool(file_worker_pool&&) noexcept = delete;
    file_worker_pool& operator=( file_worker_pool&&)noexcept = delete;

public:
    ~file_worker_pool() = default;

    std::optional<std::filesystem::path> try_get_file_object(const mwms::tags::TagId& id_file_name);
    void release(std::filesystem::path id_file_name);


   static file_worker_pool &instance(const std::vector<mwms::tags::TagId> &tags);
private:

  std::deque<std::filesystem::path> file_deque;
  std::mutex m;
  explicit file_worker_pool(const std::vector<mwms::tags::TagId> &tags);

};




#endif // FILE_WORKER_POOL_H
