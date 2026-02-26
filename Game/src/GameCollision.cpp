#include "GameCollision.h"
#include "Collision.h"
#include"Component.h"
#include "Game.h"
#include "Menu.h"

#include "QuadTree.h"

GameColision::GameColision(Game* game, FnDispacher<Entity,Entity, std::pair<bool, Entity*>>& dispacher):m_game(game),m_dispacher(dispacher)
{
}

void GameColision::UpdateCollision(QuadTree2& quadtree,Player* player)
{
	auto allentity = m_game->GetAllObject();

  
        auto other = quadtree.Queryrange(player, &quadtree.m_rootNode);
        for (auto& leave : other)
        {
            for (auto otherentity : leave.get().m_infos)
            {

                 auto collision = Sat::IsColliding(player->GetBoundingBox(), otherentity->GetBoundingBox());
                 if (collision.colide)
                 {
                     auto collisionresult = m_dispacher(*player, *otherentity);
                     if (collisionresult.first && collisionresult.second != nullptr)
                         collisionresult.second->Move(collision.MTV);
                 }

            }
        }
    
}

void GameColision::DestroyEntity()
{
    auto entity = m_game->GetAllObject();
    for (std::make_signed_t<size_t> i = entity.size() - 1; i >= 0; --i)
    {
        if (entity[i]->NeedDestroy())
        {

            delete entity[i];
            entity[i] = nullptr;
        }
    }

}

MenuColision::MenuColision(Menu* game, FnDispacher<Entity, Entity, bool>& dispacher) :m_game(game), m_dispacher(dispacher)
{
}

void MenuColision::UpdateCollision()
{
    auto entity = m_game->GetAllObject();

    for (std::make_signed_t<size_t> i = entity.size() - 1; i >= 0; --i)
    {
        for (std::make_signed_t<size_t> y = i - 1; y >= 0; --y)
        {
            auto collision = Sat::IsColliding(entity[i]->GetBoundingBox(), entity[y]->GetBoundingBox());
            if (collision.colide)
            {
                Entity* enrity1 = entity[i];
                Entity* enrity2 = entity[y];
                if (m_dispacher(*enrity1, *enrity2))
                    enrity1->Move(collision.MTV);
            }

        }
    }

}

void MenuColision::DestroyEntity()
{
    auto entity = m_game->GetAllObject();
    for (std::make_signed_t<size_t> i = entity.size() - 1; i >= 0; --i)
    {
        if (entity[i]->NeedDestroy())
        {

            delete entity[i];
            entity[i] = nullptr;
        }
    }

}