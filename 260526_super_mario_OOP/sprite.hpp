#ifndef SPRITE_HPP
#define SPRITE_HPP

#include "game_object.hpp"
#include "moving_object.hpp"
#include "section.hpp"

namespace rva {

class Player;

class Sprite : public MovingObject {
	public:
		Sprite(
			float init_x = 0, float init_y = 0, 
			float init_width = 3, float init_height = 2, 
			char init_kind = ENEMY
		);

		void horizontal_move_object(
			Sprite& self, 
			GameObject* blocks, 
			int blocks_count
		);

		void vertical_move_object(
			GameObject* blocks, 
			int blocks_count
		);

		int handle_collision(const Player& player, int& score);
		
		static Sprite* add_new_sprite(Sprite*& sprite, int& sprites_count);
		static void remove_sprite(int i, Sprite*& sprite, int& sprites_count);


};

}

#endif // SPRITE_HPP