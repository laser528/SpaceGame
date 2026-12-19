#include "L_Level.h"

#define L_RED 0
#define L_GREEN 1
#define L_BLUE 2
#define L_ALPHA 3

int level_load_from_file(const char* filename) {
	SJson* json = sj_load(filename);
	SJson* structures = sj_object_get_value(json, "Structures");
	SJson* Enemys = sj_object_get_value(json, "Enemys");
	if (!json || !structures || !Enemys) {
		slog("cant find level from file: %s", filename);
		return 0;
	}

	int i = 0;
	int idStart = 0;
	
	GFC_List* structuresList = gfc_list_new();
	
	SJson* structure = sj_array_get_nth(structures, i);

	while (structure != NULL) {
		Entity* struc;
		float scale, gravityScale;
		int interaction, collision;

		sj_get_float_value(sj_object_get_value(structure, "scale"), &scale);
		sj_get_float_value(sj_object_get_value(structure, "gravityScale"), &gravityScale);
		sj_get_integer_value(sj_object_get_value(structure, "interaction"), &interaction);
		sj_get_integer_value(sj_object_get_value(structure, "Collision"), &collision);

		struc = Structure_load_from_file_2(
				sj_object_get_string(structure, "Model"),
				scale, gravityScale, interaction, collision
			);
		gfc_list_append(structuresList, struc);
	
		SJson* color = sj_object_get_value(structure, "Color");
		sj_get_float_value(sj_array_get_nth(color, L_RED), &struc->colorMod.r);
		sj_get_float_value(sj_array_get_nth(color, L_GREEN), &struc->colorMod.g);
		sj_get_float_value(sj_array_get_nth(color, L_BLUE), &struc->colorMod.b);
		sj_get_float_value(sj_array_get_nth(color, L_ALPHA), &struc->colorMod.a);
		struc->colorMod.ct = CT_RGBAf;

		SJson* pos = sj_object_get_value(structure, "Position");
		sj_get_float_value(sj_array_get_nth(pos, 0), &struc->translation.x);
		sj_get_float_value(sj_array_get_nth(pos, 1), &struc->translation.y);
		sj_get_float_value(sj_array_get_nth(pos, 2), &struc->translation.z);
		

		i += 1;
		structure = sj_array_get_nth(structures, i);
	}
	i = 0;

	SJson* Enemy = sj_array_get_nth(Enemys, i);
	while (Enemy != NULL) {
		Entity* struc;
		int gravityPont;

		struc = Enemy_load_from_file(sj_object_get_string(Enemy, "Enemy"));


		sj_get_integer_value(sj_object_get_value(Enemy, "GravityPoint"), &gravityPont);

		SJson* pos = sj_object_get_value(Enemy, "Position");
		sj_get_float_value(sj_array_get_nth(pos, 0), &struc->translation.x);
		sj_get_float_value(sj_array_get_nth(pos, 1), &struc->translation.y);
		sj_get_float_value(sj_array_get_nth(pos, 2), &struc->translation.z);

		
		struc->gravityEntity = (Entity*)gfc_list_get_nth(structuresList, gravityPont);

		struc->gravityPoint = &(struc->gravityEntity->translation);
	

		i += 1;
		Enemy = sj_array_get_nth(Enemys, i);
	}


	SJson* Player = sj_object_get_value(json, "Player");
	Entity* struc;
	int gravityPont;

	
	struc = Player_load_from_file(sj_object_get_string(Player, "Model"));
	

	sj_get_integer_value(sj_object_get_value(Player, "GravityPoint"), &gravityPont);

	SJson* pos = sj_object_get_value(Player, "Position");
	sj_get_float_value(sj_array_get_nth(pos, 0), &struc->translation.x);
	sj_get_float_value(sj_array_get_nth(pos, 1), &struc->translation.y);
	sj_get_float_value(sj_array_get_nth(pos, 2), &struc->translation.z);
	

	struc->gravityEntity = (Entity*)gfc_list_get_nth(structuresList, gravityPont);
	struc->gravityPoint = &(struc->gravityEntity->translation);

	if (i == 0) {
		slog("No structures found in level???");
	}
	
	if (json) { sj_object_free(json); }
	return 1;
}

int free_level() {

}