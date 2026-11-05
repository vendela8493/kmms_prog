#include "sprite.hpp"
#include "level.hpp"
#include "map.hpp"
#include "player.hpp"
#include "section.hpp"

#include <cstdlib>
#include <windows.h>

using namespace rva;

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

	level.create_level(player, sprite, sprites_count, score);
	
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
			level.restart_level(player, sprite, sprites_count, score);
			continue;
		}
		
		if (player.vertical_move_object(
			level,
			level.get_elements(), level.get_count(),
			sprite, sprites_count)
			) {
			level.next_level(player, sprite, sprites_count, score);
			continue;
		}
	
		if (player.player_collision_model(level, sprite, sprites_count, score)) {
			level.restart_level(player, sprite, sprites_count, score);
			continue;
		}
		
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
				Sprite::remove_sprite(i, sprite, sprites_count);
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