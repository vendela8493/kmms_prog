#include "player.hpp"
#include "sprite.hpp"

#include <cstdlib>
#include <new>

namespace rva {

Sprite::Sprite(
	float init_x, float init_y, 
	float init_width, float init_height, char init_kind
)
	: MovingObject(init_x, init_y, init_width, init_height, init_kind) {}

void Sprite::horizontal_move_object(
	Sprite& self, 
	GameObject* blocks, 
	int blocks_count
) {
	move_by(horizontal_speed, 0);

	for (int i = 0; i < blocks_count; i++) {
		if (check_collision(blocks[i])) {
			move_by(-horizontal_speed, 0);
			horizontal_speed = -horizontal_speed;
			return;
		}
	}

	if (kind == ENEMY) {
		MovingObject tmp = *this;
		tmp.MovingObject::move(blocks, blocks_count);
		if (tmp.get_is_flying()) {
			move_by(-horizontal_speed, 0);
			horizontal_speed = -horizontal_speed;
		}
	}
}

void Sprite::vertical_move_object(
	GameObject* blocks, 
	int blocks_count
) {
	MovingObject::move(blocks, blocks_count);
}

int Sprite::handle_collision(const Player& player, int& score) {
	if (kind == ENEMY) {
		if (player.is_stomping(*this)) {
			score += 50;
			return 1;
		} else {
			return -1;
		}
	} else if (kind == COIN) {
		score += 100;
		return 1;
	}
	return 0;
}

void Sprite::remove_sprite(int idx, Sprite*& sprite, int& sprites_count) {
	sprites_count--;
	sprite[idx] = sprite[sprites_count];
	if (sprites_count == 0) {
		free(sprite);
		sprite = nullptr;
	} else {
		Sprite* temp = (Sprite*)realloc(sprite, sizeof(*sprite) * sprites_count);
		if (temp != nullptr) {
			sprite = temp;
		}
	}
}

Sprite* Sprite::add_new_sprite(Sprite*& sprite, int& sprites_count) {
	sprites_count++;
	Sprite* temp = (Sprite*)realloc( sprite, sizeof(*sprite) * sprites_count );
	if (temp != nullptr) {
		sprite = temp;
	}
	new (&sprite[sprites_count - 1]) Sprite();
	return &sprite[sprites_count - 1];
}

}