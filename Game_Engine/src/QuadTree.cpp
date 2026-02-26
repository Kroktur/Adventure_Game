#include "QuadTree.h"
#include "Entity.h" 
#include "SuperQuatTreeScene.h"
Node2::Node2(const AABB& box, const size_t& maxsize) :m_maxsize(maxsize), AABB(box), NorthWest(nullptr), NorthEast(nullptr), SouthWest(nullptr), SouthEast(nullptr)
{
}


QuadTree2::QuadTree2(const Node2& node) :m_rootNode(node)
{

}

bool QuadTree2::Insert(Entity* point, Node2* node)
{
	if (!node->IsIntersect(point->GetShape()->GetAABBBox()))
		return false;
	if (node->m_infos.size() < node->m_maxsize)
	{
		node->m_infos.push_back(point);
		return true;
	}

	if (node->NorthWest == nullptr)
	{
		Subdivded(node);
		for (auto& pointactual : node->m_infos)
		{
			if (Insert(pointactual, node->NorthWest))
				continue;

			if (Insert(pointactual, node->NorthEast))
				continue;

			if (Insert(pointactual, node->SouthWest))
				continue;

			Insert(pointactual, node->SouthEast);
		}
	}

	if (Insert(point, node->NorthWest))
		return true;
	if (Insert(point, node->NorthEast))
		return true;
	if (Insert(point, node->SouthWest))
		return true;
	if (Insert(point, node->SouthEast))
		return true;
	return false;

}

void QuadTree2::Subdivded(Node2* node)
{
	Vec2f middle = Vec2f(node->Amin.x + (node->Amax.x - node->Amin.x) / 2, node->Amin.y + (node->Amax.y - node->Amin.y) / 2);
	node->NorthWest = new Node2(AABB(node->Amin, middle), node->m_maxsize);
	node->NorthEast = new Node2(AABB(Vec2f(middle.x, node->Amin.y), Vec2f(node->Amax.x, middle.y)), node->m_maxsize);
	node->SouthWest = new Node2(AABB(Vec2f(node->Amin.x, middle.y), Vec2f(middle.x, node->Amax.y)), node->m_maxsize);
	node->SouthEast = new Node2(AABB(Vec2f(middle), node->Amax), node->m_maxsize);
}

std::vector<std::reference_wrapper<Node2>> QuadTree2::Queryrange(Entity* point, Node2* node)
{
	std::vector<std::reference_wrapper<Node2>> result;
	if (!node->IsIntersect(point->GetShape()->GetAABBBox()))
	{
		return result;
	}
	if (node->NorthEast == nullptr)
	{
		for (auto& leaves : GetLeaves(&m_rootNode))
		{
			if (node->IsIntersect(leaves))
				result.push_back(leaves);
		}
		return result;
	}
	result.append_range(Queryrange(point, node->NorthWest));
	result.append_range(Queryrange(point, node->NorthEast));
	result.append_range(Queryrange(point, node->SouthWest));
	result.append_range(Queryrange(point, node->SouthEast));
	return result;
}

std::vector<std::reference_wrapper<Node2>> QuadTree2::GetLeaves(Node2* node)
{
	std::vector<std::reference_wrapper<Node2>> result;

	if (node->NorthEast == nullptr)
	{
		result.push_back(*node);
		return result;

	}

	result.append_range(GetLeaves(node->NorthWest));
	result.append_range(GetLeaves(node->NorthEast));
	result.append_range(GetLeaves(node->SouthWest));
	result.append_range(GetLeaves(node->SouthEast));
	return result;
}

void QuadTree2::iterateLeaves(const std::function<void(const Node2&)>& fn, const Node2& root)
{
	if (!root.NorthWest)
		fn(root);
	else
	{
		iterateLeaves(fn, *root.NorthWest);
		iterateLeaves(fn, *root.NorthEast);
		iterateLeaves(fn, *root.SouthWest);
		iterateLeaves(fn, *root.SouthEast);
	}
}

void QuadTree2::clear(Node2* node)
{
	if (node->NorthEast == nullptr)
		return;
	clear(node->NorthEast);
	clear(node->NorthWest);
	clear(node->SouthEast);
	clear(node->SouthWest);

	delete node->NorthEast;
	node->NorthEast = nullptr;

	delete node->NorthWest;
	node->NorthWest = nullptr;

	delete node->SouthEast;
	node->SouthEast = nullptr;

	delete node->SouthWest;
	node->SouthWest = nullptr;
}

void QuadTree2::Update(Entity* point, const AABB& oldBoundingBox)
{
	Remove(point, oldBoundingBox, &m_rootNode);
	Insert(point, &m_rootNode);
	MergeLeaves(&m_rootNode);
}

bool QuadTree2::Remove(Entity* point, const AABB& oldBoundingBox, Node2* node)
{
	if (node == nullptr)
		throw;

	if (!node->IsIntersect(oldBoundingBox))
		return false;
	if (node->NorthEast == nullptr)
	{
		for (auto it = node->m_infos.begin(); it != node->m_infos.end(); ++it)
		{
			if (*it == point)
			{
				node->m_infos.erase(it);
				return true;
			}
		}
		return false;
	}
	if (Remove(point, oldBoundingBox, node->NorthEast))
		return true;
	if (Remove(point, oldBoundingBox, node->NorthWest))
		return true;
	if (Remove(point, oldBoundingBox, node->SouthEast))
		return true;
	if (Remove(point, oldBoundingBox, node->SouthWest))
		return true;
	return false;
}

void QuadTree2::MergeLeaves(Node2* node)
{
	if (node->NorthEast == nullptr)
		return;
	MergeLeaves(node->NorthEast);
	MergeLeaves(node->NorthWest);
	MergeLeaves(node->SouthEast);
	MergeLeaves(node->SouthWest);

	float size = node->NorthEast->m_infos.size()
		+ node->NorthWest->m_infos.size()
		+ node->SouthEast->m_infos.size()
		+ node->SouthWest->m_infos.size();
	if (size >= node->m_maxsize)
		return;
	node->m_infos.clear();
	node->m_infos.append_range(node->NorthEast->m_infos);
	node->m_infos.append_range(node->NorthWest->m_infos);
	node->m_infos.append_range(node->SouthEast->m_infos);
	node->m_infos.append_range(node->SouthWest->m_infos);
	clear(node);
}
