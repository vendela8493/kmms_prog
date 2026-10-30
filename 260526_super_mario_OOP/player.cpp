#include "level.hpp"
#include "player.hpp"
#include "sprite.hpp"

#include <cstdlib>
#include <new>

namespace rva {

Player::Player(float init_x, float init_y, float init_width, float init_height)
	: MovingObject(init_x, init_y, init_width, init_height, MARIO) {}

void Player::jump() {
	if (!is_flying) {
		vertical_speed = -1.0f;
	}
}

bool Player::is_stomping(const GameObject& enemy) const {
	return is_flying && (vertical_speed > 0) &&
		   ((y + height) <= (enemy.get_y() + enemy.get_height() * 0.5f + 1.0f));
}

void Player::remove_sprite(int idx, Sprite*& sprites, int& sprites_count) {
	sprites_count--;
	sprites[idx] = sprites[sprites_count];
	if (sprites_count == 0) {
		free(sprites);
		sprites = nullptr;
	} else {
		Sprite* temp = (Sprite*)realloc(sprites, sizeof(*sprites) * sprites_count);
		if (temp != nullptr) {
			sprites = temp;
		}
	}
}

void Player::spawn_coin(float x, float y, Sprite*& sprites, int& sprites_count) {
	sprites_count++;
	Sprite* temp = (Sprite*)realloc(sprites, sizeof(*sprites) * sprites_count);
	if (temp != nullptr) {
		sprites = temp;
	}
	new (&sprites[sprites_count - 1]) Sprite(x, y - 3, 3, 2, COIN);
	sprites[sprites_count - 1].set_vertical_speed(-0.7f);
}

bool Player::vertical_move_object(
	Level& level,
	GameObject* blocks, int blocks_count,
	Sprite*& sprites, int& sprites_count
) {
	is_flying = true;
	vertical_speed += 0.05f;
	move_by(0, vertical_speed);

	for (int i = 0; i < blocks_count; i++) {
		if (check_collision(blocks[i])) {
			if (blocks[i].get_kind() == FULL_BOX && vertical_speed < 0) {
				level.hit_block(i);
				spawn_coin(blocks[i].get_x(), blocks[i].get_y(), sprites, sprites_count);
			} else if (blocks[i].get_kind() == FINISH) {
				return true;
			}

			if (vertical_speed > 0) {
				y = blocks[i].get_y() - height;
				is_flying = false;
			} else if (vertical_speed < 0) {
				y = blocks[i].get_y() + blocks[i].get_height();
			}

			vertical_speed = 0;
			break;
		}
	}
	return false;
}

bool Player::player_collision_model(
	Level& level,
	Sprite*& sprites, int& sprites_count,
	int& score
) {
	for (int i = 0; i < sprites_count; i++) {
		if (check_collision(sprites[i])) {
			int result = sprites[i].handle_collision(*this, score);
			if (result == 1) {
				remove_sprite(i, sprites, sprites_count);
				i--;
				continue;
			} else if (result == -1) {
				return true;
			}
		}
	}
	return false;
}

}