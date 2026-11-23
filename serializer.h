#ifndef SERIALIZER_H
#define SERIALIZER_H
#include <concepts>
#include"../core/wms_seriaizable_base.h"

template<typename T,std::derived_from<T> wms_seriaizable_base>
class serializer
{
public:
  //  serializer();
};

#endif // SERIALIZER_H
