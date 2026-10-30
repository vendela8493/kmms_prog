#ifndef MAP_HPP
#define MAP_HPP

#include "game_object.hpp"

namespace rva {
	

class Player;
class Sprite;

class Map {
	private:
		int width;
		int height;
		char** grid;

		bool is_within(int x, int y) const;
		void set_cursor(int x, int y) const;

	public:
		Map(int w = 80, int h = 25);
		~Map();

		void clear_map();
		void add_object_on_map(const GameObject& obj);
		void show_score(int score);
		void show_map() const;

		int get_map_width() const;
		int get_map_height() const;
		
		void scroll_map(
			float dx, Player& player,
			GameObject* blocks, int blocks_count,
			Sprite* sprites, int sprites_count
		);
};

}

#endif // MAP_HPP