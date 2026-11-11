#ifndef FILE_MANAGER_POOL_H
#define FILE_MANAGER_POOL_H
#include"file_worker_pool.h"

class file_manager_pool
{
    file_worker_pool& pool;
public:
    file_manager_pool(file_worker_pool& file_worker_pool);
};

#endif // FILE_MANAGER_POOL_H
