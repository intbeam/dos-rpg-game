#include "actor.hpp"

MapActor::MapActor(Vector2d location) : location(location)
{
    this->direction.x = 0;
    this->direction.y = 0;
}

void MapActor::update(TileManager *tilemanager, int diff)
{
    if(this->direction.x != 0 || this->direction.y != 0)
    {        
        Vector2d size = this->get_draw_size();
        rect irect = { this->location.x, this->location.y, size.x, size.y };
        
        this->location.x += this->direction.x;
        this->location.y += this->direction.y;

        if(this->location.x < 0)
            this->location.x = 0;
        if(this->location.y < 0)
            this->location.y = 0;

        if(this->location.x != irect.left || this->location.y != irect.top)
        {
            tilemanager->invalidate(irect);
        }
    }
}

void MapActor::add_direction(Vector2d vec)
{
    this->direction.x += vec.x;
    this->direction.y += vec.y;
}


void Player::update(TileManager *tilemanager, int diff)
{
    MapActor::update(tilemanager, diff);
}

Player::Player(Vector2d loc, Sprite *sprite) : MapActor(loc), sprite(sprite)
{

}

void Player::draw(Rasterizer *rasterizer, Viewport &viewport)
{
    rasterizer->draw_sprite(this->sprite, this->location.x - viewport.view_coords.left + viewport.screen_offset.x, this->location.y - viewport.view_coords.top + viewport.screen_offset.y);    
}

Vector2d Player::get_draw_size()
{
    return Vector2d(16, 16);
    
}