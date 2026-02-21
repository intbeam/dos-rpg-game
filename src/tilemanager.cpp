#include "tilemanager.hpp"

void TileManager::generate_tiles(int numtiles)
{
    int i;
    int size = tile_width * tile_height * numtiles;
    int sq = tile_width * tile_height;
    char *ptr;
    this->tile_data = new char[size];


    ptr = this->tile_data;

    for(i = 0; i < size; i++)
    {
        *ptr = (i / sq + 18 + rand() % 4);
        ptr++;
    }

}

TileManager::TileManager(Rasterizer *rasterizer, int tile_width, int tile_height) : rasterizer(rasterizer), tile_width(tile_width), tile_height(tile_height), tile_data(0)
{
}

TileManager::~TileManager()
{
    delete this->tile_data;
}


void TileManager::draw_tile(int tileindex, rect source_rect, int destination_x, int destination_y)
{
    if(this->tile_data == 0)
    {
        throw "tile data is null";
    }

    if(tileindex < 0)
    {
        printf("Invalid tileindex");
        return;
    }
    else if(tileindex > 5)
    {
        printf("Invalid tileindex");
        return;
    }

    char *startptr = this->tile_data + (this->tile_width * this->tile_height * tileindex);

    rasterizer->copy_bits(startptr, tile_width, source_rect, destination_x, destination_y);

}

void TileManager::invalidate(rect invalidate_rect)
{
    this->invalidate_rects.push_back(invalidate_rect);
}

void TileManager::repaint(Quadrant *quadrant, Viewport view)
{
    rect *start;
    for(start = this->invalidate_rects.begin(); start < this->invalidate_rects.end(); start++)
    {
        rect redrawcoords = { 
            start->left - view.view_coords.left, 
            start->top - view.view_coords.top,
            start->width,
            start->height
        };

        if(redrawcoords.left < 0)
        {
            redrawcoords.width += redrawcoords.left;
            redrawcoords.left = 0;
            if(redrawcoords.width <= 0)
                continue;
        }

        if(redrawcoords.top < 0)
        {
            redrawcoords.height += redrawcoords.top;
            redrawcoords.top = 0;
            if(redrawcoords.height <= 0)
                continue;
        }

        

        this->draw_tiles(quadrant, redrawcoords, view.screen_offset.x + start->left, view.screen_offset.y + start->top);
    }

    this->invalidate_rects.clear();
}

void TileManager::draw_tiles(Quadrant *quadrant, rect coords, int destination_x, int destination_y)
{
    int qx = coords.left / this->tile_width;
    int qxoffset = coords.left % this->tile_width;
    int qy = coords.top / this->tile_height;
    int qyoffset = coords.top % this->tile_height;

    int qw = (coords.width) / this->tile_width;
    int qh = (coords.height) / this->tile_height;
    
    if(qw == 0)
        qw = 1;

    if(qh == 0)
        qh = 1;
    

    int qxc = 0;
    int qyc = 0;
    MapElement *elementptr;
    
    rect tilecoords = { 0, 0, 0, 0};

    for(int y = 0; y <= qh; y++)
    {        
        if(qy + y < 0)
            continue;
        
        if(qy + y > quadrant->height)
            break;

        if(y == 0)
        {
            tilecoords.top = qyoffset;
        }
        else
        {
            tilecoords.top = 0;
        }

        if(y == qh)
        {
            tilecoords.height = qyoffset;
        }
        else
        {
            tilecoords.height = this->tile_height;
        }



        
        qxc = 0;

        for(int x = 0; x <= qw; x++)
        {
            if(qx + x < 0)
            {
                continue;
            }
            if(qx + x > quadrant->width)
                break;
            

            elementptr = quadrant->get_element_at(qx + x, qy + y);            

            if(x == 0)
            {
                tilecoords.left = qxoffset;
            }
            else
            {
                tilecoords.left = 0;
            }

            if(x == qw)
            {
                tilecoords.width = qxoffset;
            }
            else
            {
                tilecoords.width = this->tile_width;
            }

            this->draw_tile(elementptr->get_tile_index(), tilecoords, destination_x + qxc - qxoffset + tilecoords.left, destination_y + qyc - qyoffset + tilecoords.top);
            
            qxc += this->tile_width;

        }

        qyc += this->tile_height;
    }

}