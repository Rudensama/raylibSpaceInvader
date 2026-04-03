#pragma once
#include <raylib.h>

class Laser
{
	public:
		Laser(Vector2 position, int speed);
		~Laser();
		void Draw();
		void Update();
		Rectangle GetRect();

		bool active;

	private:
		Vector2 position;
		int speed;

};
