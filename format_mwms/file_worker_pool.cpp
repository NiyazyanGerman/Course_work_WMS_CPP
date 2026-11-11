#include "file_worker_pool.h"
#include "tags.h"

file_worker_pool::file_worker_pool(const std::vector<mwms::tags::TagId>& tags)
{
    for(const auto& tag : tags)
    {
        file_deque.push_back(tag.value());
    }
}

std::optional<std::filesystem::path> file_worker_pool::try_get_file_object(const mwms::tags::TagId& id_file_name)
{
    std::lock_guard<std::mutex> lg{m};

    auto target = std::filesystem::path{id_file_name.value()}.lexically_normal();
    auto it = std::find(file_deque.begin(),file_deque.end(),target);

    if(it!= file_deque.end())
    {
        auto current_path = std::move(*it);
        file_deque.erase(it);

        return current_path;
    }

    return std::nullopt;

}

void file_worker_pool::release(std::filesystem::path path)
{
    std::lock_guard<std::mutex> lg{m};

    path = path.lexically_normal();

    auto it = std::find(file_deque.begin(),file_deque.end(),path);
    if(it == file_deque.end())
    {
        file_deque.push_back(std::move(path));
    }
    else
    {
        throw std::invalid_argument("this element already");
    }


}

file_worker_pool &file_worker_pool::instance(const std::vector<mwms::tags::TagId>& tags)
{
    static file_worker_pool pool(tags);
    return pool;
}
