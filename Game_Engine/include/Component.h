#pragma once
#include <functional>
#include <stdexcept>
#include <map>
template<    typename LhsBase,
             typename RhsBase = LhsBase,
             typename ReturnType = void,
             typename Fn = std::function<ReturnType(LhsBase&, RhsBase&)>>
    class DispatcherBase
{
public:
    using key_type = std::pair<std::string, std::string>;
    using value_type = Fn;

    template<typename LhsDerived, typename RhsDerived>
    void add(const Fn& fn)
    {
        key_type key = { typeid(LhsDerived).name(), typeid(RhsDerived).name() };
        auto it = m_map.find(key);

        if (it != m_map.end())
            throw std::runtime_error("Already registered");

        m_map.insert({ key, fn });
    }

    ReturnType operator()(LhsBase& lhs, RhsBase& rhs)
    {
        key_type key = { typeid(lhs).name(), typeid(rhs).name() };
        auto it = m_map.find(key);

        if (it == m_map.end())
        {
            throw std::runtime_error("Not registered");
        }

       return it->second(lhs, rhs);
    }

private:

    std::map<key_type, value_type> m_map;
};


template<    typename LhsBase,
    typename RhsBase = LhsBase,
    typename ReturnType = void,
    typename Fn = std::function<ReturnType(LhsBase&, RhsBase&)>>
    class FnDispacher
{
public:
    template<typename LhsDerived, typename RhsDerived, ReturnType(*fn2)(LhsDerived&, RhsDerived&), bool miror = false>
    void add()
    {
        auto fn = [&](LhsBase& la, RhsBase& la2)->ReturnType
            {
                return fn2(static_cast<LhsDerived&>(la), static_cast<RhsDerived&>(la2));
            };
        m_base.template add<LhsDerived, RhsDerived>(fn);

        if constexpr (!miror)
            return;
        auto fnmiror = [&](RhsBase& rhs, LhsBase& lhs)->ReturnType
            {
                return fn(lhs, rhs);
            };
        m_base.template add<RhsDerived, LhsDerived>(fnmiror);
    }

    ReturnType operator()(LhsBase& lhs, RhsBase& rhs)
    {
       return m_base(lhs, rhs);
    }
private:
    DispatcherBase<LhsBase, RhsBase, ReturnType, Fn> m_base;
};