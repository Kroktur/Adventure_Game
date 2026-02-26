#pragma once
#include <functional>
#include <vector>
#include <stdexcept>
#include <string>
#define DECLARE_COMPOSITE()\
std::string GetCompositeType() const override;\
static std::string className();

#define DEFINE_COMPOSITE(ClassName)\
template<typename type>\
std::string ClassName<type>::GetCompositeType() const{ return className();}\
template<typename type>\
std::string ClassName<type>::className(){return #ClassName;}

#define DEFINE_COMPOSITE_2TYPE(ClassName)\
template<typename type,typename type2>\
std::string ClassName<type,type2>::GetCompositeType() const { return className(); }\
template<typename type,typename type2>\
std::string ClassName<type,type2>::className() { return #ClassName; }

template<typename type>
class IComposite;

template<typename type,typename roottype>
class Root;

template<typename type>
class IComponent : public type
{
public:
    friend IComposite<type>;

    template<typename ...Arg>
    IComponent(IComposite<type>* parent,const Arg&...);
    virtual ~IComponent();

    virtual void ExecuteAction(const std::function<void(IComponent<type>*)>& action);
    void SetParent(IComposite<type>* parent);
    IComponent* GetParent();
    const IComponent* GetParent() const;
    template<typename roottype>
    Root<type, roottype>* GetRoot();
    template<typename roottype>
    const Root<type, roottype>* GetRoot() const;

    virtual std::string GetCompositeType() const = 0;
    
protected:
    virtual void AddFullTree(std::vector<IComponent*>& toAdd);
    IComposite<type>* m_parent;
};

template<typename type>
class IComposite : public IComponent<type> {
public:
    friend IComponent<type>;

    template<typename ...Arg>
	IComposite(IComposite* parent,const Arg&... arg);
     ~IComposite() override;

    std::vector<IComponent<type>*> GetChildren();
    const std::vector<IComponent<type>*> GetChildren() const;
    std::vector<IComponent<type>*> GetFullTree();
    void ExecuteAction(const std::function<void(IComponent<type>*)>& action) override;
 
    DECLARE_COMPOSITE()
protected:
    void AddFullTree(std::vector<IComponent<type>*>& toAdd) override;
private:
    void Add(IComponent<type>* data);
    void Remove(IComponent<type>* data);
    std::vector<IComponent<type>*> m_children; 
};

template<typename type,typename roottype>
class Root : public IComposite<type> {
public:
    template<typename ...Arg>
    Root(roottype* root,const Arg&... arg);
    roottype* GetScene();
    const roottype* GetScene() const;
    DECLARE_COMPOSITE()
private:
    roottype* m_root;
};

template<typename type>
class ILeaf : public IComponent<type> {
public:
    template<typename ...Arg>
    ILeaf(IComposite<type>* parent,const Arg&... arg);
    void ExecuteAction(const std::function<void(IComponent<type>*)>& action) override;
    DECLARE_COMPOSITE()
protected:
    void AddFullTree(std::vector<IComponent<type>*>& toAdd) override;
};

template <typename type>
template<typename ...Arg>
IComponent<type>::IComponent(IComposite<type>* parent,const Arg&... arg) :type(arg...), m_parent(nullptr)
{
    SetParent(parent);
}

template <typename type>
IComponent<type>::~IComponent()
{
    SetParent(nullptr);
}

template <typename type>
void IComponent<type>::ExecuteAction(const std::function<void(IComponent<type>*)>& action)
{
    action(this);
}

template <typename type>
void IComponent<type>::SetParent(IComposite<type>* parent)
{
    if (m_parent)
        m_parent->Remove(this);

    m_parent = parent;

    if (m_parent)
        m_parent->Add(this);

}

template <typename type>
IComponent<type>* IComponent<type>::GetParent()
{
    return m_parent;
}

template <typename type>
const IComponent<type>* IComponent<type>::GetParent() const
{
    return m_parent;
}

template <typename type>
template<typename roottype>
Root<type, roottype>* IComponent<type>::GetRoot()
{
    auto* curent = this;
    while (curent->GetParent() != nullptr)
    {
        curent = curent->GetParent();
    }
    return static_cast<Root<type, roottype>*>(curent);
}

template <typename type>
template<typename roottype>
const Root<type, roottype>* IComponent<type>::GetRoot() const
{
    auto* curent = this;
    while (curent->GetParent() != nullptr)
    {
        curent = curent->GetParent();
    }
    return static_cast<Root<type, roottype>*>(curent);

}

template <typename type>
void IComponent<type>::AddFullTree(std::vector<IComponent*>& toAdd)
{
    toAdd.push_back(this);
}


template <typename type>
template<typename ...Arg>
IComposite<type>::IComposite(IComposite* parent,const Arg&... arg) : IComponent<type>(parent,arg...)
{
}

DEFINE_COMPOSITE(IComposite);

template <typename type>
IComposite<type>::~IComposite()
{
    for (std::make_signed_t<size_t> i = m_children.size() - 1; i >= 0; --i)
    {
        delete m_children[i];
        m_children[i] = nullptr;
    }
    m_children.clear();
}

template <typename type>
std::vector<IComponent<type>*> IComposite<type>::GetChildren()
{
    return m_children;
}

template <typename type>
const std::vector<IComponent<type>*> IComposite<type>::GetChildren() const
{
    return m_children;
}

template <typename type>
std::vector<IComponent<type>*> IComposite<type>::GetFullTree()
{
    std::vector<IComponent<type>*> Result;
    AddFullTree(Result);
    return Result;
}

template <typename type>
void IComposite<type>::ExecuteAction(const std::function<void(IComponent<type>*)>& action)
{
    IComponent<type>::ExecuteAction(action);
    for (auto child : m_children)
        child->ExecuteAction(action);

}

template <typename type>
void IComposite<type>::AddFullTree(std::vector<IComponent<type>*>& toAdd)
{
    IComponent<type>::AddFullTree(toAdd);
    for (auto& child : m_children)
        child->AddFullTree(toAdd);
}

template <typename type>
void IComposite<type>::Add(IComponent<type>* data)
{
    m_children.push_back(data);
}

template <typename type>
void IComposite<type>::Remove(IComponent<type>* data)
{
    auto it = std::find(m_children.begin(), m_children.end(), data);
    if (it == m_children.end())
        throw std::runtime_error("Child Do Not Exist");
    m_children.erase(it);

}


template<typename type, typename roottype>
template<typename ...Arg>
Root<type, roottype>::Root(roottype* root, const Arg&... arg) :IComposite<type>(nullptr,arg...), m_root(root)
{

}
DEFINE_COMPOSITE_2TYPE(Root)
template <typename type, typename roottype>
roottype* Root<type, roottype>::GetScene()
{
    return m_root;
}

template <typename type, typename roottype>
const roottype* Root<type, roottype>::GetScene() const
{
    return m_root;
}


template <typename type>
template<typename ...Arg>
ILeaf<type>::ILeaf(IComposite<type>* parent, const Arg&... arg) :IComponent<type>(parent, arg...)
{

}
DEFINE_COMPOSITE(ILeaf);
template <typename type>
void ILeaf<type>::ExecuteAction(const std::function<void(IComponent<type>*)>& action)
{
    IComponent<type>::ExecuteAction(action);
}

template <typename type>
void ILeaf<type>::AddFullTree(std::vector<IComponent<type>*>& toAdd)
{
    IComponent<type>::AddFullTree(toAdd);
}



