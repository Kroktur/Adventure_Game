#pragma once
#include <functional>
#include <iostream>
#include "Collision.h"
#include <vector>

//template<typename type>
//class NodeBase : public AABB
//{
//public:
//	friend QuadTree;
//	NodeBase(const AABB& box, const unsigned int& maxPoint);
//
//private:
//
//	NodeBase<type>* m_NorthEast;
//	NodeBase<type>* m_NorthWest;
//	NodeBase<type>* m_SouthEast;
//	NodeBase<type>* m_SouthWest;
//
//	unsigned int m_maxPoint;
//	std::vector<std::pair<type,AABB>> m_infos;
//};
//
//template<typename type>
//class QuadTree
//{
//public:
//	QuadTree(const NodeBase<type>& node);
//
//	bool Insert(const std::pair<type, AABB>& point);
//	void iterateLeaves(const std::function<void(const NodeBase<type>&)>& fn, const NodeBase<type>& root);
//	std::vector<std::reference_wrapper<NodeBase<type>>> Queryrange(const std::pair<type, AABB>& point);
//	std::vector<std::reference_wrapper<NodeBase<type>>> GetLeaves();
//	void Update(const std::pair<type, AABB>& point);
//	NodeBase<type> m_rootNode;
//private:
//	bool Insert(const std::pair<type, AABB>& point, NodeBase<type>* node);
//	bool IsSubdived(NodeBase<type>* node);
//	bool Subdivded(NodeBase<type>* node);
//	std::vector<std::reference_wrapper<NodeBase<type>>> GetLeaves(NodeBase<type>* node);
//	std::vector<std::reference_wrapper<NodeBase<type>>> Queryrange(const std::pair<type, AABB>& point, NodeBase<type>* node);
//	void MergeLeaves(NodeBase<type>* node);
//	bool Remove(const std::pair<type, AABB>& point, NodeBase<type>* node);
//	std::vector<std::reference_wrapper<NodeBase<type>>> GetOneLeave(const std::pair<type, AABB>& point,NodeBase<type>* node);
//};
//
//template <typename type>
//NodeBase<type>::NodeBase(const AABB& box, const unsigned int& maxPoint): AABB(box)
//	, m_maxPoint(maxPoint)
//	, m_NorthEast(nullptr)
//	, m_NorthWest(nullptr)
//	, m_SouthEast(nullptr)
//	, m_SouthWest(nullptr)
//{
//}
//template<typename type>
//QuadTree<type>::QuadTree(const NodeBase<type>& node) : m_rootNode(node)
//{
//}
//
//template <typename type>
//bool QuadTree<type>::Insert(const std::pair<type,AABB>& point)
//{
//	return Insert(point, &m_rootNode);
//}
//
//template <typename type>
//void QuadTree<type>::iterateLeaves(const std::function<void(const NodeBase<type>&)>& fn,
//	const NodeBase<type>& root)
//{
//	if (!root.m_NorthWest)
//		fn(root);
//	else
//	{
//		iterateLeaves(fn, *root.m_NorthWest);
//		iterateLeaves(fn, *root.m_NorthEast);
//		iterateLeaves(fn, *root.m_SouthWest);
//		iterateLeaves(fn, *root.m_SouthEast);
//	}
//}
//
//template <typename type>
//std::vector<std::reference_wrapper<NodeBase<type>>> QuadTree<type>::Queryrange(
//	const std::pair<type, AABB>& point)
//{
//	return  Queryrange(point, &m_rootNode);
//}
//
//template <typename type>
//std::vector<std::reference_wrapper<NodeBase<type>>> QuadTree<type>::GetLeaves()
//{
//	return GetLeaves(&m_rootNode);
//}
//
//template <typename type>
//void QuadTree<type>::Update(const std::pair<type, AABB>& point)
//{
//	auto leave = GetOneLeave(point, &m_rootNode);
//	if (leave.size() !=1)
//		return;
//	if (!Remove(point,&leave[0].get()))
//		return;
//	if (!Insert(point,&leave[0].get()))
//	{
//		if (!Insert(point,&m_rootNode))
//			return;
//		
//	}
//	MergeLeaves(&m_rootNode);
//}
//
//template <typename type>
//bool QuadTree<type>::Insert(const std::pair<type, AABB>& point, NodeBase<type>* node)
//{
//	if (!node->IsIntersect(point.second))
//		return false;
//
//	// Test if max not reached
//	if (node->m_infos.size() < node->m_maxPoint)
//	{
//		node->m_infos.push_back(point);
//		return true;
//	}
//
//	if (node->m_NorthWest == nullptr)
//	{
//		Subdivded(node);
//		for (auto& pointactual : node->m_infos)
//		{
//			if (Insert(pointactual, node->m_NorthWest))
//				continue;
//
//			if (Insert(pointactual, node->m_NorthEast))
//				continue;
//
//			if (Insert(pointactual, node->m_SouthWest))
//				continue;
//
//			Insert(pointactual, node->m_SouthEast);
//		}
//	}
//
//	if (Insert(point, node->m_NorthWest))
//		return true;
//	if (Insert(point, node->m_NorthEast))
//		return true;
//	if (Insert(point, node->m_SouthWest))
//		return true;
//	if (Insert(point, node->m_SouthEast))
//		return true;
//	return false;
//}
//
//template <typename type>
//bool QuadTree<type>::IsSubdived(NodeBase<type>* node)
//{
//	return node->m_NorthEast != nullptr;
//}
//
//template <typename type>
//bool QuadTree<type>::Subdivded(NodeBase<type>* node)
//{
//	Vec2f middle = Vec2f(node->Amin.x + (node->Amax.x - node->Amin.x) / 2, node->Amin.y + (node->Amax.y - node->Amin.y) / 2);
//	node->m_NorthWest = new NodeBase<type>(AABB(node->Amin, middle), node->m_maxPoint);
//	node->m_NorthEast = new NodeBase<type>(AABB(Vec2f(middle.x, node->Amin.y), Vec2f(node->Amax.x, middle.y)), node->m_maxPoint);
//	node->m_SouthWest = new NodeBase<type>(AABB(Vec2f(node->Amin.x, middle.y), Vec2f(middle.x, node->Amax.y)), node->m_maxPoint);
//	node->m_SouthEast = new NodeBase<type>(AABB(Vec2f(middle), node->Amax), node->m_maxPoint);
//	return true;
//}
//
//template <typename type>
//std::vector<std::reference_wrapper<NodeBase<type>>> QuadTree<type>::GetLeaves(
//	NodeBase<type>* node)
//{
//	std::vector<std::reference_wrapper<NodeBase<type>>> result;
//
//	if (!IsSubdived(node))
//	{
//		result.push_back(*node);
//		return result;
//
//	}
//
//	result.append_range(GetLeaves(node->m_NorthWest));
//	result.append_range(GetLeaves(node->m_NorthEast));
//	result.append_range(GetLeaves(node->m_SouthWest));
//	result.append_range(GetLeaves(node->m_SouthEast));
//	return result;
//}
//
//template <typename type>
//std::vector<std::reference_wrapper<NodeBase<type>>> QuadTree<type>::Queryrange(
//	const std::pair<type, AABB>& point, NodeBase<type>* node)
//{
//	std::vector<std::reference_wrapper<NodeBase<type>>> result;
//	if (!node->IsIntersect( point.second))
//	{
//		return result;
//	}
//	if (!IsSubdived(node))
//	{
//		for (auto& leaves : GetLeaves())
//		{
//			if (node->IsIntersect(leaves))
//				result.push_back(leaves);
//		}
//		return result; 
//	}
//	result.append_range(Queryrange(point, node->m_NorthWest));
//	result.append_range(Queryrange(point, node->m_NorthEast));
//	result.append_range(Queryrange(point, node->m_SouthWest));
//	result.append_range(Queryrange(point, node->m_SouthEast));
//	return result;
//}
//
//template <typename type>
//void QuadTree<type>::MergeLeaves(NodeBase<type>* node)
//{
//	if (!node->m_NorthEast)
//		return;
//	 auto size = 
//	 	node->m_NorthWest->m_infos.size()
//	+ node->m_NorthEast->m_infos.size()
//	+ node->m_SouthWest->m_infos.size()
//	+ node->m_SouthEast->m_infos.size();
//	 if (size < node->m_maxPoint)
//		 return;
//	MergeLeaves(node->m_NorthEast);
//	MergeLeaves(node->m_NorthWest);
//	MergeLeaves(node->m_SouthWest);
//	MergeLeaves(node->m_SouthEast);
//
//	node->m_infos.clear();
//	node->m_infos.append_range(node->m_NorthWest->m_infos);
//	node->m_infos.append_range(node->m_NorthEast->m_infos);
//	node->m_infos.append_range(node->m_SouthWest->m_infos);
//	node->m_infos.append_range(node->m_SouthEast->m_infos);
//	delete node->m_NorthWest;
//	node->m_NorthWest = nullptr;
//	delete node->m_NorthEast;
//	node->m_NorthEast = nullptr;
//	delete node->m_SouthWest;
//	node->m_SouthWest = nullptr;
//	delete node->m_SouthEast;
//	node->m_SouthEast = nullptr;
//}
//
//template <typename type>
//bool QuadTree<type>::Remove(const std::pair<type, AABB>& point, NodeBase<type>* node)
//{
// for (auto it = node->m_infos.begin() ; it != node->m_infos.end();++it)
// {
//
//	 if (it->first == point.first)
//	 {
//		 node->m_infos.erase(it);
//		 return	true;
//	 }
// }
// return false;
//}
//
//template <typename type >
//std::vector<std::reference_wrapper<NodeBase<type>>> QuadTree<type>::GetOneLeave(
//	const std::pair<type, AABB>& point, NodeBase<type>* node)
//{
//	std::vector<std::reference_wrapper<NodeBase<type>>> result;
//	if (!node->IsIntersect(point.second))
//	{
//		return result;
//	}
//	if (!IsSubdived(node))
//	{
//		result.push_back(std::reference_wrapper<NodeBase<type>>(*node));
//		return result;
//	}
//	result.append_range(GetOneLeave(point, node->m_NorthEast));
//	result.append_range(GetOneLeave(point, node->m_NorthWest));
//	result.append_range(GetOneLeave(point, node->m_SouthEast));
//	result.append_range(GetOneLeave(point, node->m_SouthWest));
//	return result;
//}

class Entity;
class Point;
class QuadTree2;

struct Node2 :public AABB
{
	friend QuadTree2;
	Node2(const AABB& box, const size_t& maxsize);

	Node2* NorthWest;
	Node2* NorthEast;
	Node2* SouthWest;
	Node2* SouthEast;

	size_t m_maxsize;
	std::vector<Entity*> m_infos;
};


class QuadTree2
{
public:
	QuadTree2(const Node2& node);
	Node2 m_rootNode;
	bool Insert(Entity* point,Node2* node);
	void Subdivded(Node2* node);
	std::vector<std::reference_wrapper<Node2>> Queryrange(Entity* point, Node2* node);
	std::vector<std::reference_wrapper<Node2>> GetLeaves(Node2* node);
	void iterateLeaves(const std::function<void(const Node2&)>& fn, const Node2& root);
	void clear(Node2* node);
	void Update(Entity* point, const AABB& oldBoundingBox);
	bool Remove(Entity* point, const AABB& oldBoundingBox, Node2* node);
	void MergeLeaves(Node2* node);
};




