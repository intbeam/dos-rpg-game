/* Copyright 2021 Intbeam

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), 
to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, 
and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. 
IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, 
WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

*/

#include "main.hpp"

// Game entrypoint
int main(int argc, char** argv)
{
    VgaDisplayAdapter display_adapter;    
    VgaPixelWriter pixel_writer = VgaPixelWriter(display_adapter.get_surface_dimensions());    
    
    KeyboardDeviceReader keyb;

    PassthroughInputMapper inputmapper = PassthroughInputMapper(keyb);    
    InputManager input_manager;
    ControlMapper default_map;

    input_manager.add_mapper(inputmapper);

    int x = 50, y = 50;
    int i, j, c;


    palette_24bpp pal;
    SpriteManager manager;
    TgaImageReader reader;

    Rasterizer *rasterizer = new PixelRasterizer(pixel_writer);
    TileManager *tilemanager = new TileManager(rasterizer, 20, 20);
    
    MapLoader *mloader = new RandomMapLoader();
    Map *themap;    
    Quadrant *cq;
    rect srect = {0, 0, 20, 20};
    Viewport vp;

    int update = 0;

    vp.view_coords.left = 0;
    vp.view_coords.top = 0;
    vp.view_coords.width = 320 - 40;
    vp.view_coords.height = 200 - 20;
    vp.screen_offset.x = 40;
    vp.screen_offset.y = 20;
    Vector2d playerpos = Vector2d(20, 20);
    


    Sprite *sprite;
    

    int sprites_loaded;

    reader.load_palette("char.tga", pal);

    display_adapter.set_palette(pal);

    tilemanager->generate_tiles(5);

    themap = new Map(1, 1, 128, 128, mloader);

    cq = themap->load_quadrant(0, 0);


    sprite = reader.load_sprite(manager, "char.tga", sprites_loaded); 

    Player player(playerpos, sprite);

    //tilemanager->draw_tiles(cq, vp.view_coords, 0, 0);    

    rect screenrect = { 0, 0, 320 - 40, 200 - 20 };
    int movespeed = 2;
    tilemanager->invalidate(vp.view_coords);

    while(true)
    {        
        input_manager.update();
        
        player.update(tilemanager, 0);

        display_adapter.begin_frame();

        if(input_manager.get_state(default_map.map_virtual_key(Player_Move_East)).is_held())
        {
            //player.add_direction(Vector2d(movespeed, 0));
            vp.view_coords.left++;
            tilemanager->invalidate(screenrect);
        }
        else if(input_manager.get_state(default_map.map_virtual_key(Player_Move_East)).is_released())
        {
            //player.add_direction(Vector2d(-movespeed, 0));
        }

        if(input_manager.get_state(default_map.map_virtual_key(Player_Move_West)).is_held())
        {
            //player.add_direction(Vector2d(-movespeed, 0));
            vp.view_coords.left--;
            tilemanager->invalidate(screenrect);
        }
        else if(input_manager.get_state(default_map.map_virtual_key(Player_Move_West)).is_released())
        {
            //player.add_direction(Vector2d(movespeed, 0));
        }

        if(input_manager.get_state(default_map.map_virtual_key(Player_Move_South)).is_pressed())
        {
            player.add_direction(Vector2d(0, movespeed));
        }
        else if(input_manager.get_state(default_map.map_virtual_key(Player_Move_South)).is_released())
        {
            player.add_direction(Vector2d(0, -movespeed));
        }

        if(input_manager.get_state(default_map.map_virtual_key(Player_Move_North)).is_pressed())
        {
            player.add_direction(Vector2d(0, -movespeed));
        }
        else if(input_manager.get_state(default_map.map_virtual_key(Player_Move_North)).is_released())
        {
            player.add_direction(Vector2d(0, movespeed));
        }

        /*vp.view_coords.left =
            (player.location.x + vp.view_coords.width / 2 - 8) ;
        vp.view_coords.top =
            (player.location.y + vp.view_coords.height / 2 - 8);*/
        
        if(vp.view_coords.left < 0)
            vp.view_coords.left = 0;
        if(vp.view_coords.top < 0)
            vp.view_coords.top = 0;

        tilemanager->repaint(cq, vp);        

        player.draw(rasterizer, vp);
        
        display_adapter.end_frame();


    }

    delete rasterizer;

    getchar();
    
    return 0;
}
