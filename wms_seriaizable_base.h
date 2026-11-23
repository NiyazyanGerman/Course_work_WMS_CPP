#ifndef WMS_SERIAIZABLE_BASE_H
#define WMS_SERIAIZABLE_BASE_H

#include"../format_mwms/file_formater.h"
#include<memory>
#include<tuple>
#include<array>

template<std::size_t N>
struct FixedString
{

    constexpr FixedString(const char (&str)[N])
    {

       std::ranges::copy_n(str,N - 1 ,name_format.begin());
    }

    constexpr bool operator==(const FixedString& other) const = default;

   constexpr operator std::string_view() const
    {
        return {name_format.begin(), name_format.end()};
    }
    constexpr operator std::string() const
    {
        return {name_format.begin(), name_format.end()};
    }
    std::array<char,N-1> name_format;

};


template<FixedString format_name, typename Type>
struct Binding
{
    using type = Type;
    static constexpr auto name = format_name;
    Type value{};
};


template<FixedString TargetName, typename... Bindings>
struct TypeRegistry;


template<FixedString TargetName, typename FirstType, typename... Rest>
struct TypeRegistry<TargetName, Binding<TargetName, FirstType>, Rest...> {
    using type = FirstType;
};

template<FixedString TargetName, typename NotMatchBinding, typename... Rest>
struct TypeRegistry<TargetName, NotMatchBinding, Rest...> {
    using type = typename TypeRegistry<TargetName, Rest...>::type;
};

template<FixedString TargetName>
struct TypeRegistry<TargetName>
{
    static_assert(false,"this type is not in this Registry");
};

template<FixedString TargetName, typename... Bindings>
using GetTypeByBoundName = typename TypeRegistry<TargetName, Bindings...>::type;


template<FixedString search_name,std::size_t index,typename ... Binding>
struct GetIndexByBoundName;



template<FixedString searh_name,std::size_t index, typename FirstType, typename... Rest>
struct GetIndexByBoundName<searh_name,index,Binding<searh_name,FirstType>,Rest...>
{
    static constexpr std::size_t value = index;
};

template<FixedString search_name,std::size_t index,typename OldOtherBinding,typename ... Rest>
struct GetIndexByBoundName<search_name,index,OldOtherBinding,Rest...>
{
    static constexpr std::size_t value = GetIndexByBoundName<search_name,index + 1,Rest...>::value;
};




 template<FixedString search_name,typename... Bindings>
 struct has_field_name;

 template<FixedString search_name,typename FirstType,typename ...Rest>
 struct has_field_name<search_name,Binding<search_name,FirstType>, Rest...>
 {
     static constexpr bool field = true;

 };

 template<FixedString search_name,FixedString NoMatchingBindings,typename FirstType,typename ...Rest>
 struct has_field_name<search_name,Binding<NoMatchingBindings,FirstType>,Rest...>
 {
     static constexpr bool field = has_field_name<search_name,Rest...>::field;
 };


 template<FixedString search_name>
 struct has_field_name<search_name>
 {
     static constexpr bool field = false;
};



class wms_seriaizable_base
{
public:
    wms_seriaizable_base();

protected:
    template<typename... AllBindings>
    struct schema
    {
        template<FixedString name>
        using TypeOf = GetTypeByBoundName<name, AllBindings...>;

        std::tuple<AllBindings...> storage;

        template<FixedString name>
        decltype(auto) get() const
        {
            constexpr std::size_t index = GetIndexByBoundName<name, 0, AllBindings...>::value;
            return std::get<index>(storage);
        }

        template<FixedString name, typename T>
        void set(T&& push_value)
        {
            constexpr std::size_t index = GetIndexByBoundName<name, 0, AllBindings...>::value;
            std::get<index>(storage).value = std::forward<T>(push_value);
        }

        template<std::size_t I>
        decltype(auto) get() const
        {
            return std::get<I>(storage);
        }


        template<std::size_t I>
        decltype(auto) get()
        {
            return std::get<I>(storage);
        }

        template<FixedString name>
        decltype(auto) get()
        {
            constexpr std::size_t index = GetIndexByBoundName<name, 0, AllBindings...>::value;
            return std::get<index>(storage);
        }

        template<std::size_t I, typename T>
        void set(T&& push_value)
        {
            std::get<I>(storage).value = std::forward<T>(push_value);
        }

        void for_each(auto&& visitor) const
        {
            impl(std::forward<decltype(visitor)>(visitor), std::make_index_sequence<sizeof...(AllBindings)>{});
        }

        void for_each(auto&& visitor)
        {
            impl(std::forward<decltype(visitor)>(visitor), std::make_index_sequence<sizeof...(AllBindings)>{});
        }

        constexpr std::size_t size() const noexcept
        {
            return std::tuple_size_v<decltype(storage)>;
        }

    private:
        template<std::size_t... Is>
        void impl(auto&& visitor, std::index_sequence<Is...>) const
        {
            ([&]() {
                using CurrentBinding = std::tuple_element_t<Is, std::tuple<AllBindings...>>;
                const auto& val = get<Is>().value;
                visitor(std::type_identity<CurrentBinding>{}, val);
            }(), ...);
        }

        template<std::size_t... Is>
        void impl(auto&& visitor, std::index_sequence<Is...>)
        {
            ([&]() {
                using CurrentBinding = std::tuple_element_t<Is, std::tuple<AllBindings...>>;
                auto& val = get<Is>().value;
                visitor(std::type_identity<CurrentBinding>{}, val);
            }(), ...);
        }
    };


    virtual void formater(std::any serializble_object_schema) = 0;

    virtual ~wms_seriaizable_base() = default;
};




#endif // WMS_SERIAIZABLE_BASE_H
