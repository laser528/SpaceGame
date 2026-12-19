#pragma once

#include "gfc_input.h"
#include "gfc_primitives.h"
#include "L_Entity.h"
#include "gf3d_mesh.h"
#include "L_gameTime.h"
#include "gf2d_font.h"
#include "gf2d_sprite.h"
#include "L_Menu.h"



typedef struct
{
	int             health;
	int             speed;
	float           gravityRadius; // to create bounding box in gfc primatives
	
	int				AbilityStartTime;
	int             ability;

}StructureData;



Entity* Structure_load_from_file(const char* filename, float scale, float gravityScale);
Entity* Structure_Interaction_load_from_file(const char* filename, float scale, float gravityScale, int interaction);
Entity* Structure_load_from_file_2(const char* filename, float scale, float gravityScale, int interaction, int collision);


//int player_think(Entity* self);
//int player_update(Entity* self);