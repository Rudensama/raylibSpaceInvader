#pragma once
#include "spaceship.h"
#include "obstacle.h"
#include "alien.h"
#include "mysteryship.h"
#include <fstream>
#include <iostream>

class Game
{
	public:
		Game();
		~Game();
		void Draw();
		void Update();
		void HandleInput();

		int lives;
		bool run;
		int score;
		int highScore;
		Music music;

	private:
		void DeleteInactiveLasers();
		std::vector<Obstacle> CreateObstacles();
		std::vector<Alien> CreateAliens();
		void MoveAliens();
		void MoveDownAliens(int distance);
		void AlienShootLaser();
		void CheckForCollisions();
		void GameOver();
		void Reset();
		void InitGame();
		void CheckForHighScore();
		void SaveHighScoreToFile(int highScore);
		int LoadHighScoreFromFile();

		Spaceship spaceship;
		std::vector<Obstacle> obstacles;
		std::vector<Alien> aliens;
		int aliensDirection;
		std::vector<Laser> alienLasers;
		constexpr static float alienLaserShootInterval = 0.35;
		float timeLastAlienFired;
		MysteryShip mysteryship;
		float mysteryShipSpawnInterval;
		float timeLastSpawn;
		Sound explosionSound;
};