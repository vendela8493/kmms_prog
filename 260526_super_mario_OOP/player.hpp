#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "game_object.hpp"
#include "moving_object.hpp"
#include "section.hpp"

namespace rva {
	
class Level;
class Sprite;

class Player : public MovingObject {
	private:
		void remove_sprite(int idx, Sprite*& sprites, int& sprites_count);
		void spawn_coin(float x, float y, Sprite*& sprites, int& sprites_count);
		
	public:
		Player(
			float init_x = 0, float init_y = 0,
			float init_width = 3, float init_height = 3
		);

		void jump();

		bool vertical_move_object(
			Level& level,
			GameObject* blocks, int blocks_count,
			Sprite*& sprites, int& sprites_count
		);

		bool player_collision_model(
			Level& level,
			Sprite*& sprites, int& sprites_count,
			int& score
		);

		bool is_stomping(const GameObject& enemy) const;
};

}

#endif // PLAYER_HPP