#include "sprite.hpp"
#include "level.hpp"
#include "map.hpp"
#include "player.hpp"
#include "section.hpp"

#include <cstdlib>
#include <new>
#include <windows.h>

using namespace rva;

Sprite* add_new_sprite(Sprite*& sprite, int& sprites_count);

void spawn_coin(float x, float y, Sprite*& sprite, int& sprites_count);

void create_level(
	int current_level, Player& player, Level& level, 
	Sprite*& sprite, int& sprites_count, int& score
);

void kill_player(
	Player& player, Level& level, Sprite*& sprite,
	int& sprites_count, int& score, int& current_level
);

void switch_level(
	Player& player, Level& level, Sprite*& sprite,
	int& sprites_count, int& score
);

void player_collision_model(
	Player& player, Sprite*& sprite, int& sprites_count,
	Level& level, int& score, int& current_level
);

void remove_sprite(int i, Sprite*& sprite, int& sprites_count);

int main()
{
	const int MAP_WIDTH = 80;
	const int MAP_HEIGHT = 25;

	Map map(MAP_WIDTH, MAP_HEIGHT);
	
	Player player;
	
	Level level;
	
	Sprite* sprite = nullptr;
	int sprites_count = 0;
	
	int score = 0;
	int current_level = 1;
	int max_level = 3;

	
	create_level(current_level, player, level, sprite, sprites_count, score);
	
	do {
		map.clear_map();
		
		if (GetKeyState(VK_SPACE) < 0) {
			player.jump();
		}
		
		if (GetKeyState('A') < 0) {
			map.scroll_map(
				1, player, level.get_elements(),
				level.get_count(), sprite, sprites_count
			);
		}

		if (GetKeyState('D') < 0) {
			map.scroll_map(
				-1, player, level.get_elements(),
				level.get_count(), sprite, sprites_count
			);
		}
		
		if (player.get_y() > map.get_map_height()) {
			kill_player(player, level, sprite, sprites_count, score, current_level);
			continue;
		}
		
		float hit_x = 0, hit_y = 0;
		int hit_idx = -1;
		
		char hit = player.move_and_check(
			level.get_elements(), level.get_count(),
			hit_x, hit_y, hit_idx
		);
		
		if (hit == FULL_BOX) {
			level.hit_block(hit_idx);
			spawn_coin(hit_x, hit_y, sprite, sprites_count);
		} else if (hit == FINISH) {
			switch_level(player, level, sprite, sprites_count, score);
			continue;
		}
	
		player_collision_model(
			player, sprite, sprites_count, level, score, current_level
		);
		
		for (int i = 0; i < level.get_count(); i++) {
			map.add_object_on_map(level.get_elements()[i]);
		}
		
		for (int i = 0; i < sprites_count; i++) {
			sprite[i].horizontal_move_object(
				sprite[i], level.get_elements(), level.get_count()
			);
			sprite[i].vertical_move_object(
				level.get_elements(), level.get_count()
			);
			
			if (sprite[i].get_y() > map.get_map_height()) {
				remove_sprite(i, sprite, sprites_count);
				i--;
				continue;
			}
			map.add_object_on_map(sprite[i]);
		}
		
		map.add_object_on_map(player);
		map.show_score(score);
		
		map.show_map();
		
		Sleep(10);
	} while (GetKeyState(VK_ESCAPE) >= 0);
	
	free(sprite);
	
	return 0;
}

Sprite* add_new_sprite(Sprite*& sprite, int& sprites_count) {
	sprites_count++;
	Sprite* temp = (Sprite*)realloc( sprite, sizeof(*sprite) * sprites_count );
	if (temp != nullptr) {
		sprite = temp;
	}
	new (&sprite[sprites_count - 1]) Sprite();
	return &sprite[sprites_count - 1];
}

void spawn_coin(float x, float y, Sprite*& sprite, int& sprites_count) {
	*add_new_sprite(sprite, sprites_count) = Sprite(x, y - 3, 3, 2, COIN);
	sprite[sprites_count - 1].set_vertical_speed(-0.7f);
}

void create_level(
	int current_level, Player& player, Level& level, 
	Sprite*& sprite, int& sprites_count, int& score
) {
	system("color 9F");
	
	level.load(current_level);
	
	free(sprite);
	sprites_count = 0;
	sprite = nullptr;
	
	player = Player(39, 10);
	
	if (current_level == 1) {
		*add_new_sprite(sprite, sprites_count) = Sprite(25, 10, 3, 2, ENEMY);
		*add_new_sprite(sprite, sprites_count) = Sprite(80, 10, 3, 2, ENEMY);
	}
	else if (current_level == 2) {
		*add_new_sprite(sprite, sprites_count) = Sprite(25, 10, 3, 2, ENEMY);
		*add_new_sprite(sprite, sprites_count) = Sprite(80, 10, 3, 2, ENEMY);
		*add_new_sprite(sprite, sprites_count) = Sprite(65, 10, 3, 2, ENEMY);
		*add_new_sprite(sprite, sprites_count) = Sprite(120, 10, 3, 2, ENEMY);
		*add_new_sprite(sprite, sprites_count) = Sprite(160, 10, 3, 2, ENEMY);
		*add_new_sprite(sprite, sprites_count) = Sprite(175, 10, 3, 2, ENEMY);
	}
	else if (current_level == 3) {
		*add_new_sprite(sprite, sprites_count) = Sprite(25, 10, 3, 2, ENEMY);
		*add_new_sprite(sprite, sprites_count) = Sprite(50, 10, 3, 2, ENEMY);
		*add_new_sprite(sprite, sprites_count) = Sprite(80, 10, 3, 2, ENEMY);
		*add_new_sprite(sprite, sprites_count) = Sprite(90, 10, 3, 2, ENEMY);
		*add_new_sprite(sprite, sprites_count) = Sprite(120, 10, 3, 2, ENEMY);
		*add_new_sprite(sprite, sprites_count) = Sprite(130, 10, 3, 2, ENEMY);
	}
}

void kill_player(
	Player& player, Level& level, Sprite*& sprite,
	int& sprites_count, int& score, int& current_level
) {
	system("color 4F");
	Sleep(500);
	score = 0;
	create_level(current_level, player, level, sprite, sprites_count, score);
}

void switch_level(
	Player& player, Level& level,
	Sprite*& sprite, int& sprites_count, int& score
) {
	level.next_level();
	system("color 2F");
	Sleep(500);
	create_level(level.get_current_level(), player, level, sprite, sprites_count, score);
}

void player_collision_model(
	Player& player, Sprite*& sprite, int& sprites_count, 
	Level& level, int& score, int& current_level
) {
	for (int i = 0; i < sprites_count; i++) {
		if (player.check_collision(sprite[i])) {
			int result = sprite[i].handle_collision(player, score);
			
			if (result == 1) {
				remove_sprite(i, sprite, sprites_count);
				i--;
				continue;
			} else if (result == -1) {
				kill_player(player, level, sprite, sprites_count, score, current_level);
				return;
			}
		}
	}
}

void remove_sprite(int i, Sprite*& sprite, int& sprites_count) {
	sprites_count--;
	sprite[i] = sprite[sprites_count];
	if (sprites_count == 0) {
		free(sprite);
		sprite = nullptr;
	} else {
		Sprite* temp = (Sprite*)realloc(sprite, sizeof(*sprite) * sprites_count);
		
		if (temp != nullptr)
			sprite = temp;
	}	
}