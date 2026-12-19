

#include "L_Menu.h"

int menuState = 1;
int Render = 1;
int Option = 1; // Start, EnemyCreator, Quit
int shop = 0;


Sprite* bg2 = NULL;
void showShop() {
	if (bg2 == NULL) {
		bg2 = gf2d_sprite_load_image("images/ui/default.png");
	}

	gf2d_sprite_draw_image(bg2, gfc_vector2d(0, 0));
	gf2d_font_draw_line_tag("1. Extra Speed 20$", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(500, 250));
	gf2d_font_draw_line_tag("2. Higher Jumps 20$", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(500, 300));
	gf2d_font_draw_line_tag("3. Further Dashes 20$", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(500, 350));
	gf2d_font_draw_line_tag("4. Slow fall 20$", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(500, 400));
	gf2d_font_draw_line_tag("5. Crash power 20$", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(500, 450));
	gf2d_font_draw_line_tag("6. Extra Money 20$", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(500, 500));
}

int setShop(int i) {
	shop = i;
}



int Menu() {
	if (shop) {
		showShop();
	}

	if (menuState == 1) {
		return renderMenu();
	} 
	if (menuState == 2) {
		return renderGameMenu();
	}
	if (menuState == 0) {
		Entity* player = getPlayer();
		if (player != NULL) {
			PlayerData* pData = (PlayerData*)player->data;
			char str[100];
			sprintf(str, "$%i", pData->Money);
			gf2d_font_draw_line_tag(str, FT_H1, GFC_COLOR_GREEN, gfc_vector2d(10, 10));
		}

		
		if (gfc_input_key_released("ESCAPE")) {
			menuState = 2;
			Render = 1;
			return 1;
		}
	}
	return 0;
}



int renderGameMenu() {
	GFC_Color colors[2] = { GFC_COLOR_WHITE, GFC_COLOR_WHITE};
	colors[Option] = GFC_COLOR_YELLOW;
	gf2d_font_draw_line_tag("Continue Game", FT_H1, colors[0], gfc_vector2d(500, 250));
	gf2d_font_draw_line_tag("Quit Game", FT_H1, colors[1], gfc_vector2d(500, 300));
	
	if (gfc_input_key_released("UP")) {
		Option = !Option;
	}
	if (gfc_input_key_released("DOWN")) {
		Option = !Option;
	}
	if (gfc_input_key_released("SPACE")) {
		if (Option == 0) {
			menuState = 0;
			Render = 0;
		} else {
			menuState = 1;
			Render = 1;

			Entity_full_Free();
			exit(1);
		}
	}

	return Render;
}


int renderMenu() {
	GFC_Color colors[3] = {GFC_COLOR_WHITE, GFC_COLOR_WHITE, GFC_COLOR_WHITE};
	colors[Option] = GFC_COLOR_YELLOW;
	gf2d_font_draw_line_tag("Enemy Creator", FT_H1, colors[0], gfc_vector2d(300, 500));
	gf2d_font_draw_line_tag("Start Game", FT_H1, colors[1], gfc_vector2d(550, 500));
	gf2d_font_draw_line_tag("Quit Game", FT_H1, colors[2], gfc_vector2d(750, 500));

	if (gfc_input_key_released("RIGHT")) {
		Option = (Option + 1) % 3;
	}
	if (gfc_input_key_released("LEFT")) {
		Option -= 1;
		if (Option < 0) Option = 2;
	}
	if (gfc_input_key_released("SPACE")) {
		if (Option == 0) {

		} else if(Option == 1) {
			menuState = 0;
			level_load_from_file("Levels/Level_World_1.json");
			Render = 0;
			

		}
		else {
			exit(0);
		}
	}

	return Render;
}