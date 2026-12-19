#include "L_Structure.h"
#include "gf3d_obj_load.h"
#include "L_Structure_interactions.h"


int checkSphereCollision(Entity* self, Entity* target) {
	GFC_Sphere targetSphere = gfc_sphere(target->translation.x, target->translation.y, target->translation.z, target->radius);
	GFC_Sphere selfSphere = gfc_sphere(self->translation.x, self->translation.y, self->translation.z, self->radius);

	return gfc_sphere_overlap(selfSphere, targetSphere);
}

int checkEdgeToMesh(Entity* self, Entity* target) {
	MeshPrimitive* prim;
	GFC_Vector3D collisionPoint;
	GFC_Sphere targetSphere;
	GFC_Vector3D direction;

	targetSphere = gfc_sphere(target->translation.x, target->translation.y, target->translation.z, target->radius);
	direction = gfc_vector3d_subbed(self->translation, target->translation);

	gfc_vector3d_normalize(&direction);

	GFC_Edge3D edge = gfc_edge3d_from_vectors(
		target->translation,
		gfc_vector3d_added(gfc_vector3d_scaled(direction, target->radius), target->translation)
	);

	

	int c = gfc_list_get_count(self->model->mesh->primitives);

	for (int i = 0; i < c; i++) {
		prim = gfc_list_nth(self->model->mesh->primitives, i);
		if (!prim)continue;
		for (int j = 0; j < prim->objData->face_count; j++) {


			GFC_Triangle3D tri = gfc_triangle(
				gfc_vector3d_added(gfc_vector3d_scaled_by_3D(prim->objData->faceVertices[prim->objData->outFace[j].verts[0]].vertex, self->scale), self->translation),
				gfc_vector3d_added(gfc_vector3d_scaled_by_3D(prim->objData->faceVertices[prim->objData->outFace[j].verts[1]].vertex, self->scale), self->translation),
				gfc_vector3d_added(gfc_vector3d_scaled_by_3D(prim->objData->faceVertices[prim->objData->outFace[j].verts[2]].vertex, self->scale), self->translation)
			);

			if (gfc_triangle_edge_test(edge, tri, &collisionPoint)) {
				target->lastCollisionPoint = collisionPoint;
				return 1;
			}
				
		}
	}
	return 0;
	/*for (int i=0; )*/
}

int testGravity(Entity* self, Entity* target) {

}


Entity* Structure_load_from_file(const char* filename, float scale, float gravityScale) {
	Entity* structure = Entity_load_from_file(filename);

	structure->data = gfc_allocate_array(sizeof(StructureData), 1);
	

	StructureData* sData = (structure->data);

	//sData.cameraRotation = gfc_vector3d(0, 0, 0);
	//sData.speed = 250;

	
	sData->gravityRadius = scale * gravityScale;
	structure->radius = scale;
	structure->scale = gfc_vector3d(scale, scale, scale);
	structure->Think = NULL;
	structure->team = -1;
	structure->Collision = checkEdgeToMesh;

	return structure;
}

int Option2 = 0;
Sprite* bg = NULL;
void RenderShop(Entity* self) {
	Entity* player = getPlayer();
	slog("shop");
	if (!self && !self->data) return;
	if (!player && !player->data) return;


	StructureData* selfData = (StructureData*)self->data;
	PlayerData* aData = (PlayerData*)player->data;

	
	if (gfc_vector3d_magnitude_between(self->translation, player->translation) < 20) {
		setShop(1);

		if (gfc_input_key_released("1")) {
			if (aData->Money >= 20) {
				aData->speed = 2;
				aData->Money -= 20;
			}
			
		}
		if (gfc_input_key_released("2")) {
			if (aData->Money >= 20) {
				aData->jumpPower = 2;
				aData->Money -= 20;
			}

		}
		if (gfc_input_key_released("3")) {
			if (aData->Money >= 20) {
				aData->dashPower = 2;
				aData->Money -= 20;
			}

		}
		if (gfc_input_key_released("4")) {
			if (aData->Money >= 20) {
				aData->fallPower = 0.5;
				aData->Money -= 20;
			}

		}
		if (gfc_input_key_released("5")) {
			if (aData->Money >= 20) {
				aData->crashPower = 2;
				aData->Money -= 20;
			}

		}
		if (gfc_input_key_released("6")) {
			if (aData->Money >= 20) {
				aData->Money += 20;
			}

		}
	}
	else
	{
		setShop(0);
	}
}

Entity* Structure_Interaction_load_from_file(const char* filename, float scale, float gravityScale, int interaction) {
	Entity* structure = Entity_load_from_file(filename);

	structure->data = gfc_allocate_array(sizeof(StructureData), 1);


	StructureData* sData = (structure->data);

	//sData.cameraRotation = gfc_vector3d(0, 0, 0);
	//sData.speed = 250;


	sData->gravityRadius = scale * gravityScale;
	structure->radius = scale;
	structure->scale = gfc_vector3d(scale, scale, scale);
	structure->team = -1;
	sData->ability = 0;
	slog("Inter %i", interaction);
	switch (interaction) {
	case 1:
		structure->colorMod = GFC_COLOR_BLUE;
		structure->Think = boost_panel;
		break;
	case 2:
		structure->colorMod = GFC_COLOR_BROWN;
		structure->Think = tar_panel;
		break;
	case 3:
		structure->colorMod = GFC_COLOR_GREEN;
		structure->Think = bounce_panel;
		break;
	case 4:
		structure->colorMod = GFC_COLOR_MAGENTA;
		structure->Think = Zero_G_panel;
		break;
	case 5:
		structure->colorMod = GFC_COLOR_DARKYELLOW;
		structure->Think = G_Switcher_panel;
		break;
	case 6:
		structure->Think = RenderShop;
		slog("Renderara");
		break;
	default:
		structure->Think = NULL;
		break;
	}

	/*structure->Think = NULL;*/
	structure->team = -1;
	structure->Collision = NULL;

	return structure;
}

Entity* Structure_load_from_file_2(const char* filename, float scale, float gravityScale, int interaction, int collision) {
	Entity* structure = Entity_load_from_file(filename);

	structure->data = gfc_allocate_array(sizeof(StructureData), 1);


	StructureData* sData = (structure->data);

	//sData.cameraRotation = gfc_vector3d(0, 0, 0);
	//sData.speed = 250;


	sData->gravityRadius = scale * gravityScale;
	structure->radius = scale;
	structure->scale = gfc_vector3d(scale, scale, scale);
	structure->team = -1;
	sData->ability = 0;
	structure->Collision = NULL;
	structure->team = -1;

	switch (interaction) {
	case 1:
		structure->colorMod = GFC_COLOR_BLUE;
		structure->Think = boost_panel;
		break;
	case 2:
		structure->colorMod = GFC_COLOR_BROWN;
		structure->Think = tar_panel;
		break;
	case 3:
		structure->colorMod = GFC_COLOR_GREEN;
		structure->Think = bounce_panel;
		break;
	case 4:
		structure->colorMod = GFC_COLOR_MAGENTA;
		structure->Think = Zero_G_panel;
		break;
	case 5:
		structure->colorMod = GFC_COLOR_DARKYELLOW;
		structure->Think = G_Switcher_panel;
		break;
	case 6:
		structure->Think = RenderShop;
		break;
	default:
		structure->Think = NULL;
		break;
	}

	/*structure->Think = NULL;*/
	if (collision) {

		structure->Collision = checkEdgeToMesh;
	}


	return structure;
}
