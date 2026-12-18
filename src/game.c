#include <SDL.h>            
#include <time.h>

#include "simple_json.h"
#include "simple_logger.h"

#include "gfc_input.h"
#include "gfc_config_def.h"
#include "gfc_vector.h"
#include "gfc_matrix.h"
#include "gfc_audio.h"
#include "gfc_string.h"
#include "gfc_actions.h"

#include "gf2d_sprite.h"
#include "gf2d_font.h"
#include "gf2d_actor.h"
#include "gf2d_mouse.h"

#include "gf3d_vgraphics.h"
#include "gf3d_pipeline.h"
#include "gf3d_swapchain.h"

#include "gf3d_mesh.h"
#include "model.h"
#include "entity.h"
#include "player.h"
#include "wall.h"
#include "camera.h"
#include "level.h"
#include "enemy.h"
#include "glass.h"

extern int __DEBUG;

static int _done = 0;
static Uint32 frame_delay = 33;
static float fps = 0;

void parse_arguments(int argc,char *argv[]);
void game_frame_delay();


typedef enum
{
    LS_NONE = 0,
    LS_MAIN_MENU,
    LS_MAIN_LEVEL,
    LS_CUSTOM
}LevelState;



void exitGame()
{
    _done = 1;
}


int main(int argc,char *argv[])
{
    //local variables
    Model* model;
    Sprite *bg;
    GFC_Matrix4 mat;
    
    GFC_Vector3D offset = { 0,-10,0 };
    Level* level;
    Entity* player;

    Uint8 paused = 0;
    Uint8 newLevel = 0;
    Uint8 levelCooldown = 300;
    Uint8 levelCounter = 0;
    Uint8 lastLevel = 0;
    Uint8 isDungeon = 0;

    paused = 0;

    srand(time(NULL));

    SDL_Init(SDL_INIT_AUDIO);

    if (SDL_Init(SDL_INIT_AUDIO) == -1)
    {
        slog("Failed to initiate audio!");
        return 1;
    }

    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 5, 2048);

    //initializtion    
    parse_arguments(argc,argv);
    init_logger("gf3d.log",0);
    slog("gf3d begin");
    //gfc init
    
    gfc_input_init("config/input.cfg");

    gfc_config_def_init();

    gfc_action_init(1024);

    //TO DO! Init audio!
    //Need to init SDL first!

    //gf3d init
    gf3d_vgraphics_init("config/setup.cfg");
    gf2d_font_init("config/font.cfg");
    gf2d_actor_init(1000);

    entityInit(10000);
    player = playerEntityNew(gfc_vector3d(3, 3, 10));
    
    //game init
    gfc_matrix4_identity(mat);
   

    srand(SDL_GetTicks());
    slog_sync();

    //bg = gf2d_sprite_load_image("images/bg_flat.png");

    gf2d_mouse_load("actors/mouse.actor");
    
    //Level Stuff
    //level = levelLoad("level/textLevel.level");
    
    //Entity* floor = entityNew(); //"models/dino/dino.json"
    //Model* floor = model_load("models/floor/floor.json");
    //Entity* wall = spawnWall(gfc_vector3d(0,0,-10),floor);
    //wall->rotation = gfc_vector3d(0,0,0);

    //Model* dino = model_load("models/dino/dino.model");
    //Entity* wall2 = spawnWall(gfc_vector3d(5,5,0),dino);

    //Entity* wall3 = spawnWall(gfc_vector3d(50, 50, 0), dino);

    //level = levelLoadTest();
    level = mainMenu();

    //Entity* enemy = enemyEntityNew(gfc_vector3d(20, 20, 0), ROLE_SUICIDER);
    //Entity* enemy2 = enemyEntityNew(gfc_vector3d(20, 20, 0), ROLE_TRASH);
    //Entity* enemy3 = enemyEntityNew(gfc_vector3d(20, 20, 0), ROLE_STATION);
    //Entity* enemy4 = enemyEntityNew(gfc_vector3d(20, 20, 0), ROLE_MOTHER);
    //Entity* enemy5 = enemyEntityNew(gfc_vector3d(20, 20, 0), ROLE_FLY_SNIP);


    
    //Mix_Music* music = Mix_LoadMUS("audio/Remember Quake - 1.mp3");
    //Mix_PlayMusic(music, -1);

    // main game loop    
    while(!_done)
    {
        slog_sync();

        gfc_input_update();
        gf2d_mouse_update();
        gf2d_font_update();
        //camera updates
        gf3d_vgraphics_render_start();

        //Draw Sky here

        //3D draw
        
        //slog("Mouse X: %f\nMouse Y: %f", gf2d_mouse_get_position().x, gf2d_mouse_get_position().y);

        if (newLevel && newLevel != lastLevel)
        {
            levelCounter = 0;
            //Change the level
            killLevel(level);
            player->hp = player->maxHp;

            switch (newLevel)
            {
                case LS_MAIN_MENU:
                    //Load main menu
                    level = mainMenu();
                    isDungeon = 0;
                    canAttack(player,1);
                    break;

                case LS_MAIN_LEVEL:
                    //Load main level
                    level = genTest();
                    isDungeon = 0;
                    canAttack(player,1);
                    break;

                case LS_CUSTOM:

                    //Load the level editor thing?
                    level = viewDungeon();
                    isDungeon = 1;
                    canAttack(player,0);

                    break;

                default:
                    slog("No level enum for this level!");
                }

                newLevel = 0;
            
        }
        else
        {
            newLevel = 0;
        }
        
        if (!isDungeon)
        {
            switch (paused)
            {
            case 1:
                entityDrawAll();
                break;
            default:
                entityThinkAll();
                entityFreeAll();
                entityUpdateAll();
                entityTouchAll();
                entityDrawAll();
                //levelDraw(level);

                break;
            }

            if (gfc_input_key_pressed("'"))
            {
                killPlayer();
            }
        }
        else
        {
            entityThinkUpdatePlayer();
            entityFreeAll();
            entityTouchAll();
            entityDrawAll();

            //Do checks to increase room size etc

            // killLevel
            //level = rebuildLevel();

            if (gfc_input_key_pressed("h"))
            {
                //H increases the room's size by 1
                customDungeonRoomSize(1);
                slog("\nIncreased the dungeon's room size by 1!");
            }
            
            if (gfc_input_key_pressed("j"))
            {
                //J Decreases the room's size by 1 to a min of 3
                customDungeonRoomSize(0);
                slog("\nDecreased the dungeon's room size by 1!");
            }

            if (gfc_input_key_pressed("n"))
            {
                //N Increases the depth by 1

                customDepthChange(1);
                slog("\nIncreased the dungeon's depth by 1!");
            }

            if (gfc_input_key_pressed("m"))
            {
                //M Decreases the depth by 1 to a min of 3

                customDepthChange(0);
                slog("\Decreased the dungeon's depth by 1!");
            }

            if (gfc_input_key_pressed("1"))
            {
                customDungeonSpawners();
                slog("Dungeon can now spawn spawners!");
            }

            if (gfc_input_key_pressed("2"))
            {
                customDungeonFreeze();
                slog("Dungeon can now spawn freeze traps!");
            }

            if (gfc_input_key_pressed("3"))
            {
                customDungeonGravity();
                slog("Dungeon can now spawn gravity traps!");
            }

            if (gfc_input_key_pressed("4"))
            {
                customDungeonFling();
                slog("Dungeon can now spawn fling traps!");
            }

            if (gfc_input_key_pressed("5"))
            {
                customDungeonQuake();
                slog("Dungeon can now spawn Quake Power ups!");
            }

            if (gfc_input_key_pressed("k"))
            {
                killLevel(level);
                level = viewDungeon();
                slog("Remaking the level!");
            }

            if (gfc_input_key_pressed("l"))
            {
                slog("Trying to save the level!");
                saveLevelToJson(level);
            }
        }
        

        if (isPlayerDead())
        {
            slog("Player is dead!");
            resetPlayer();

            lastLevel = newLevel;
            newLevel = LS_MAIN_MENU;
        }
        else
        {
            if (gfc_input_key_pressed("p"))
            {
                if (paused == 1)
                {
                    paused = 0;
                }
                else
                {
                    paused = 1;
                }
            }

            if (gfc_input_key_pressed("o"))
            {
                if (levelCounter > levelCooldown)
                {
                    lastLevel = newLevel;
                    newLevel = LS_MAIN_LEVEL;
                }


            }

            if (gfc_input_key_pressed("i"))
            {
                if (levelCounter > levelCooldown)
                {
                    lastLevel = newLevel;
                    newLevel = LS_MAIN_MENU;
                }

            }

            if (gfc_input_key_pressed("u"))
            {
                if (levelCounter > levelCooldown)
                {
                    lastLevel = newLevel;
                    newLevel = LS_CUSTOM;
                }

            }



            levelCounter++;
        }

        
        //gf2d_font_draw_line_tag("POOP!",FT_H1,GFC_COLOR_WHITE,gfc_vector2d(20,20));

       
        //2D draws
        //gf2d_sprite_draw_image(bg,gfc_vector2d(0,0));
        gf2d_font_draw_line_tag("ALT+F4 to exit",FT_H1,GFC_COLOR_WHITE, gfc_vector2d(10,10));
        gf2d_mouse_draw();

        gf3d_vgraphics_render_end();
        if (gfc_input_command_down("exit"))
        {
            _done = 1; // exit condition
        }
        game_frame_delay();
    }    
    vkDeviceWaitIdle(gf3d_vgraphics_get_default_logical_device());    
    //cleanup
    slog("gf3d program end");
    exit(0);
    slog_sync();
    return 0;
}

void parse_arguments(int argc,char *argv[])
{
    int a;

    for (a = 1; a < argc;a++)
    {
        if (strcmp(argv[a],"--debug") == 0)
        {
            __DEBUG = 1;
        }
    }    
}

void game_frame_delay()
{
    Uint32 diff;
    static Uint32 now;
    static Uint32 then;
    then = now;
    slog_sync();// make sure logs get written when we have time to write it
    now = SDL_GetTicks();
    diff = (now - then);
    if (diff < frame_delay)
    {
        SDL_Delay(frame_delay - diff);
    }
    fps = 1000.0/MAX(SDL_GetTicks() - then,0.001);
//     slog("fps: %f",fps);
}
/*eol@eof*/
