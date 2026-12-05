#include <iostream>
#include <fstream>
#include <cmath>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>

using namespace sf;
using namespace std;

// ---------------------------------------------------------------
// LEVEL GENERATION AND TILE RENDERING
// Solid tiles: '#' 'G' 'V' 'C' 'S' 'B' 'M' 'R'
// Special tiles: 'H' ladder, 'Y' breakable vine, 'Z' swing vine,
//                'P' pillar, 'W' water, 'F' waterfall, 'E' exit
// ---------------------------------------------------------------

void place_row(char** lvl, int row, int c1, int c2, char ch)
{
	for (int j = c1; j <= c2; j += 1)
		lvl[row][j] = ch;
}

void place_col(char** lvl, int r1, int r2, int col, char ch)
{
	for (int i = r1; i <= r2; i += 1)
		lvl[i][col] = ch;
}

void load_screen(char** lvl, int level, int screen, int height, int width)
{
	for (int i = 0; i < height; i += 1)
		for (int j = 0; j < width; j += 1)
			lvl[i][j] = ' ';

	if (level == 1)
	{
		if (screen == 0)
		{
			place_row(lvl, 11, 0, 5, 'G');
			place_row(lvl, 11, 8, 11, 'G');
			place_row(lvl, 11, 14, 17, 'G');
			place_col(lvl, 12, 13, 1, 'P');
			place_col(lvl, 12, 13, 4, 'P');
			place_row(lvl, 12, 9, 10, 'S');
		}
		else if (screen == 1)
		{
			place_row(lvl, 8, 11, 14, 'G');
			place_row(lvl, 10, 6, 9, 'G');
			place_row(lvl, 11, 0, 3, 'G');
			place_row(lvl, 11, 15, 17, 'G');
			place_col(lvl, 11, 13, 7, 'P');
			place_col(lvl, 11, 13, 9, 'P');
		}
		else if (screen == 2)
		{
			place_row(lvl, 9, 12, 14, 'G');
			place_row(lvl, 11, 0, 2, 'G');
			place_row(lvl, 11, 3, 6, 'C');
			place_row(lvl, 11, 7, 10, 'G');
			place_row(lvl, 11, 15, 17, 'G');
			place_col(lvl, 12, 13, 8, 'P');
		}
		else if (screen == 3)
		{
			lvl[4][13] = 'E';
			place_col(lvl, 5, 10, 8, 'H');
			place_row(lvl, 5, 9, 14, 'G');
			place_row(lvl, 11, 0, 9, 'G');
			place_col(lvl, 12, 13, 2, 'P');
			place_col(lvl, 12, 13, 6, 'P');
		}
	}
	else if (level == 2)
	{
		if (screen == 0)
		{
			place_col(lvl, 5, 10, 12, 'H');
			place_row(lvl, 5, 13, 15, 'M');
			place_col(lvl, 7, 10, 2, 'H');
			place_row(lvl, 7, 3, 6, 'M');
			place_row(lvl, 9, 9, 11, 'B');
			place_row(lvl, 10, 9, 11, 'B');
			place_row(lvl, 11, 0, 17, 'M');
		}
		else if (screen == 1)
		{
			place_row(lvl, 8, 6, 9, 'M');
			place_col(lvl, 8, 10, 10, 'H');
			place_row(lvl, 9, 12, 14, 'B');
			place_row(lvl, 10, 3, 5, 'B');
			place_row(lvl, 10, 12, 14, 'B');
			place_row(lvl, 11, 0, 17, 'M');
		}
		else if (screen == 2)
		{
			place_col(lvl, 7, 10, 5, 'H');
			place_row(lvl, 7, 6, 10, 'M');
			place_row(lvl, 9, 2, 4, 'B');
			place_row(lvl, 10, 2, 4, 'B');
			place_row(lvl, 10, 12, 15, 'B');
			place_row(lvl, 11, 0, 17, 'M');
		}
		else if (screen == 3)
		{
			place_col(lvl, 5, 10, 9, 'H');
			place_row(lvl, 5, 10, 14, 'M');
			place_col(lvl, 8, 10, 2, 'H');
			place_row(lvl, 8, 3, 7, 'M');
			place_row(lvl, 11, 0, 17, 'M');
		}
		else if (screen == 4)
		{
			lvl[6][11] = 'E';
			place_col(lvl, 7, 10, 7, 'H');
			place_row(lvl, 7, 8, 12, 'M');
			place_row(lvl, 9, 4, 6, 'B');
			place_row(lvl, 10, 4, 6, 'B');
			place_row(lvl, 11, 0, 17, 'M');
		}
	}
	else if (level == 3)
	{
		if (screen == 0)
		{
			for (int r = 0; r <= 7; r += 1)
				place_row(lvl, r, 9, 10, 'F');
			place_row(lvl, 8, 8, 9, 'R');
			place_row(lvl, 9, 5, 6, 'R');
			place_row(lvl, 9, 11, 12, 'R');
			place_row(lvl, 11, 0, 3, 'R');
			place_row(lvl, 11, 14, 17, 'R');
			for (int r = 11; r <= 13; r += 1)
				place_row(lvl, r, 4, 13, 'W');
		}
		else if (screen == 1)
		{
			place_col(lvl, 0, 3, 13, 'Z');
			place_col(lvl, 4, 10, 7, 'Y');
			place_row(lvl, 4, 8, 11, 'R');
			lvl[4][15] = 'R';
			place_row(lvl, 8, 3, 6, 'R');
			place_row(lvl, 11, 0, 17, 'R');
		}
		else if (screen == 2)
		{
			place_col(lvl, 7, 10, 7, 'Y');
			place_row(lvl, 7, 8, 11, 'R');
			place_row(lvl, 9, 3, 5, 'R');
			place_row(lvl, 9, 13, 15, 'R');
			place_row(lvl, 10, 3, 5, 'R');
			place_row(lvl, 10, 13, 15, 'R');
			place_row(lvl, 11, 0, 17, 'R');
		}
		else if (screen == 3)
		{
			place_row(lvl, 9, 7, 8, 'R');
			place_row(lvl, 9, 10, 11, 'R');
			place_row(lvl, 11, 0, 5, 'R');
			place_row(lvl, 11, 12, 17, 'R');
			for (int r = 11; r <= 13; r += 1)
				place_row(lvl, r, 6, 11, 'W');
		}
		else if (screen == 4)
		{
			place_col(lvl, 2, 5, 7, 'Z');
			place_row(lvl, 6, 1, 5, 'R');
			place_col(lvl, 6, 10, 6, 'Y');
			place_row(lvl, 6, 9, 13, 'R');
			place_row(lvl, 11, 0, 17, 'R');
		}
		else if (screen == 5)
		{
			lvl[7][6] = 'E';
			place_row(lvl, 8, 4, 8, 'R');
			place_col(lvl, 8, 10, 9, 'Y');
			place_row(lvl, 11, 0, 17, 'R');
		}
	}
}

bool is_solid_char(char c)
{
	return c == '#' || c == 'G' || c == 'V' || c == 'C' || c == 'S' || c == 'B' || c == 'M' || c == 'R';
}

// Applies saved per-screen crumbling and breakable-vine states onto a fresh layout
void apply_tile_states(char** lvl, int** crumble_grid, int** vine_grid, int height, int width)
{
	for (int r = 0; r < height; r += 1)
	{
		for (int c = 0; c < width; c += 1)
		{
			if (lvl[r][c] == 'C' && crumble_grid[r][c] < 0)
				lvl[r][c] = ' ';
			if (lvl[r][c] == 'Y' && vine_grid[r][c] < 0)
				lvl[r][c] = ' ';
		}
	}
}

// Initializes per-screen crumbling and vine grids for a whole level
void init_level_tile_states(int crumble_screens[][14][18], int vine_screens[][14][18], int total_screens, int height, int width)
{
	for (int s = 0; s < total_screens; s += 1)
		for (int r = 0; r < height; r += 1)
			for (int c = 0; c < width; c += 1)
			{
				crumble_screens[s][r][c] = 0;
				vine_screens[s][r][c] = 0;
			}
}

// Copies a screen's saved crumble/vine rows into the active 2D pointers
void bind_screen_tile_states(int crumble_screens[][14][18], int vine_screens[][14][18], int** crumble, int** vine, int screen, int height, int width)
{
	for (int r = 0; r < height; r += 1)
		for (int c = 0; c < width; c += 1)
		{
			crumble[r][c] = crumble_screens[screen][r][c];
			vine[r][c] = vine_screens[screen][r][c];
		}
}

// Saves active 2D crumble/vine rows back into the per-screen storage
void save_screen_tile_states(int crumble_screens[][14][18], int vine_screens[][14][18], int** crumble, int** vine, int screen, int height, int width)
{
	for (int r = 0; r < height; r += 1)
		for (int c = 0; c < width; c += 1)
		{
			crumble_screens[screen][r][c] = crumble[r][c];
			vine_screens[screen][r][c] = vine[r][c];
		}
}

void enter_screen(char** lvl, int** crumble, int** vine, int crumble_screens[][14][18], int vine_screens[][14][18], int level, int screen, int height, int width)
{
	load_screen(lvl, level, screen, height, width);
	bind_screen_tile_states(crumble_screens, vine_screens, crumble, vine, screen, height, width);
	apply_tile_states(lvl, crumble, vine, height, width);
}

// Maps each level character to its index in tileSprite[]
int tile_number(char c)
{
	const char keys[15] = { '#', 'G', 'V', 'P', 'C', 'B', 'M', 'R', 'S', 'H', 'E', 'Y', 'Z', 'W', 'F' };
	const int vals[15] = { 0,   1,   2,   2,   3,   4,   5,   6,   7,   8,   9,   10,  11,  12,  13 };
	for (int i = 0; i < 15; i += 1)
	{
		if (c == keys[i])
			return vals[i];
	}
	return -1;
}

void display_level(RenderWindow& window, char** lvl, Sprite& bgSprite, Sprite tileSprite[], int height, int width, int cell_size)
{
	window.draw(bgSprite);
	for (int i = 0; i < height; i += 1)
	{
		for (int j = 0; j < width; j += 1)
		{
			int t = tile_number(lvl[i][j]);
			if (t >= 0)
			{
				tileSprite[t].setPosition(j * cell_size, i * cell_size);
				window.draw(tileSprite[t]);
			}
		}
	}
}

// ---------------------------------------------------------------
// COLLISION AND STRING/RNG UTILITIES
// ---------------------------------------------------------------

bool is_solid(char** lvl, float x, float y, int height, int width, int cell_size)
{
	if (x < 0 || x >= width * cell_size || y >= height * cell_size)
		return true;
	if (y < 0)
		return false;
	return is_solid_char(lvl[(int)y / cell_size][(int)x / cell_size]);
}

bool is_ladder(char** lvl, float x, float y, int height, int width, int cell_size)
{
	if (x < 0 || x >= width * cell_size || y < 0 || y >= height * cell_size)
		return false;
	char c = lvl[(int)y / cell_size][(int)x / cell_size];
	return c == 'H' || c == 'Y';
}

bool is_floor(char** lvl, float x, float y, int height, int width, int cell_size)
{
	if (is_solid(lvl, x, y, height, width, cell_size))
		return true;
	return is_ladder(lvl, x, y, height, width, cell_size) && !is_ladder(lvl, x, y - cell_size, height, width, cell_size);
}

bool rects_overlap(float ax, float ay, float aw, float ah, float bx, float by, float bw, float bh)
{
	return ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by;
}

int random_number(long long& seed, int max)
{
	seed = (seed * 1103515245 + 12345) % 2147483648;
	return (int)((seed / 65536) % max);
}

int pick_ground_row(char** lvl, int col, int height, long long& seed)
{
	int candidates[14];
	int number = 0;
	for (int row = 2; row < height; row += 1)
	{
		if (is_solid_char(lvl[row][col]) && lvl[row][col] != 'C'
			&& lvl[row - 1][col] == ' ' && lvl[row - 2][col] == ' ')
		{
			candidates[number] = row;
			number += 1;
		}
	}
	if (number == 0)
		return -1;
	return candidates[random_number(seed, number)];
}

void append_text(char dest[], const char src[])
{
	int d = 0;
	while (dest[d] != '\0')
		d += 1;

	int i = 0;
	while (src[i] != '\0')
	{
		dest[d] = src[i];
		d += 1;
		i += 1;
	}
	dest[d] = '\0';
}

void append_number(char dest[], int number)
{
	char digits[12];
	int count = 0;
	if (number == 0)
	{
		digits[count] = '0';
		count += 1;
	}
	while (number > 0)
	{
		digits[count] = '0' + (number % 10);
		count += 1;
		number /= 10;
	}

	int d = 0;
	while (dest[d] != '\0')
		d += 1;

	for (int i = count - 1; i >= 0; i -= 1)
	{
		dest[d] = digits[i];
		d += 1;
	}
	dest[d] = '\0';
}

// ---------------------------------------------------------------
// PLAYER MOVEMENT, GRAVITY, CRUMBLING GIRDERS & VINES
// ---------------------------------------------------------------

void player_move_x(char** lvl, float& player_x, float player_y, float dx, int screen_width, int cell_size, int height, int width, int Pheight, int Pwidth)
{
	float new_x = player_x + dx;
	if (new_x < 0)
		new_x = 0;
	if (new_x > screen_width - Pwidth)
		new_x = screen_width - Pwidth;

	float edge_x = (dx > 0) ? (new_x + Pwidth - 1) : new_x;
	bool hit = is_solid(lvl, edge_x, player_y, height, width, cell_size)
		|| is_solid(lvl, edge_x, player_y + Pheight / 2, height, width, cell_size)
		|| is_solid(lvl, edge_x, player_y + Pheight - 1, height, width, cell_size);

	if (!hit)
	{
		player_x = new_x;
	}
	else
	{
		int col = (int)edge_x / cell_size;
		player_x = (dx > 0) ? (col * cell_size - Pwidth) : ((col + 1) * cell_size);
	}
}

void player_input(char** lvl, float& player_x, float& player_y, float& velocityY, bool& onGround, bool& facingRight, bool& ducking, bool& climbing, int& Pheight, int Pwidth, int stand_height, int duck_height, float speed, float jump_speed, float climb_speed, int screen_width, int cell_size, int height, int width)
{
	bool left = Keyboard::isKeyPressed(Keyboard::Left);
	bool right = Keyboard::isKeyPressed(Keyboard::Right);
	bool up = Keyboard::isKeyPressed(Keyboard::Up);
	bool down = Keyboard::isKeyPressed(Keyboard::Down);
	bool jump = Keyboard::isKeyPressed(Keyboard::Space);
	float center_x = player_x + Pwidth / 2;

	if (!climbing && !ducking)
	{
		bool ladder_mid = is_ladder(lvl, center_x, player_y + Pheight / 2, height, width, cell_size);
		bool ladder_feet = is_ladder(lvl, center_x, player_y + Pheight - 1, height, width, cell_size);
		bool ladder_below = is_ladder(lvl, center_x, player_y + Pheight + 1, height, width, cell_size);

		if ((up && (ladder_mid || ladder_feet)) || (down && ladder_below && !left && !right))
		{
			climbing = true;
			onGround = false;
			velocityY = 0;
			player_x = (int)center_x / cell_size * cell_size + cell_size / 2 - Pwidth / 2;
		}
	}

	if (climbing)
	{
		onGround = false;
		velocityY = 0;
		if (jump)
		{
			climbing = false;
			velocityY = jump_speed;
		}
		else if (left || right)
		{
			climbing = false;
		}
		else if (up)
		{
			player_y -= climb_speed;
			if (!is_ladder(lvl, center_x, player_y + Pheight / 2, height, width, cell_size))
			{
				player_y = ((int)(player_y + Pheight) / cell_size) * cell_size - Pheight;
				climbing = false;
			}
		}
		else if (down)
		{
			player_y += climb_speed;
			if (is_solid(lvl, center_x, player_y + Pheight, height, width, cell_size))
			{
				player_y = ((int)(player_y + Pheight) / cell_size) * cell_size - Pheight;
				climbing = false;
			}
		}
		if (climbing)
			return;
	}

	bool want_duck = down && onGround;
	if (want_duck && !ducking)
	{
		ducking = true;
		Pheight = duck_height;
		player_y += stand_height - duck_height;
	}
	else if (!want_duck && ducking)
	{
		float new_top = player_y - (stand_height - duck_height);
		bool blocked = is_solid(lvl, player_x, new_top, height, width, cell_size)
			|| is_solid(lvl, player_x + Pwidth / 2, new_top, height, width, cell_size)
			|| is_solid(lvl, player_x + Pwidth - 1, new_top, height, width, cell_size);
		if (!blocked)
		{
			ducking = false;
			Pheight = stand_height;
			player_y = new_top;
		}
	}

	float dx = 0;
	if (left)
	{
		dx -= speed;
		facingRight = false;
	}
	if (right)
	{
		dx += speed;
		facingRight = true;
	}
	if (dx != 0)
		player_move_x(lvl, player_x, player_y, dx, screen_width, cell_size, height, width, Pheight, Pwidth);

	if (jump && onGround && !ducking)
	{
		velocityY = jump_speed;
		onGround = false;
	}
}

void player_gravity(char** lvl, float& velocityY, bool& onGround, float gravity, float terminal_velocity, float& player_x, float& player_y, int cell_size, int height, int width, int Pheight, int Pwidth)
{
	float new_y = player_y + velocityY;
	float left_x = player_x;
	float mid_x = player_x + Pwidth / 2;
	float right_x = player_x + Pwidth - 1;

	if (velocityY >= 0)
	{
		float feet_y = new_y + Pheight;
		if (is_floor(lvl, left_x, feet_y, height, width, cell_size)
			|| is_floor(lvl, mid_x, feet_y, height, width, cell_size)
			|| is_floor(lvl, right_x, feet_y, height, width, cell_size))
		{
			player_y = ((int)feet_y / cell_size) * cell_size - Pheight;
			velocityY = 0;
			onGround = true;
			return;
		}
		player_y = new_y;
		onGround = false;
	}
	else
	{
		onGround = false;
		if (new_y < 0)
		{
			player_y = 0;
			velocityY = 0;
		}
		else if (is_solid(lvl, left_x, new_y, height, width, cell_size)
			|| is_solid(lvl, mid_x, new_y, height, width, cell_size)
			|| is_solid(lvl, right_x, new_y, height, width, cell_size))
		{
			player_y = ((int)new_y / cell_size + 1) * cell_size;
			velocityY = 0;
		}
		else
		{
			player_y = new_y;
		}
	}

	velocityY += gravity;
	if (velocityY >= terminal_velocity)
		velocityY = terminal_velocity;
}

void update_crumbling(char** lvl, int** crumble, float player_x, float player_y, int Pheight, int Pwidth, bool onGround, int height, int width, int cell_size)
{
	if (onGround)
	{
		int row = (int)(player_y + Pheight + 1) / cell_size;
		for (int k = 0; k < 3; k += 1)
		{
			int col = (int)(player_x + k * (Pwidth - 1) / 2) / cell_size;
			if (row < height && col >= 0 && col < width && lvl[row][col] == 'C' && crumble[row][col] == 0)
				crumble[row][col] = 1;
		}
	}

	for (int r = 0; r < height; r += 1)
	{
		for (int c = 0; c < width; c += 1)
		{
			if (crumble[r][c] > 0)
			{
				crumble[r][c] += 1;
				if (crumble[r][c] >= 30)
				{
					lvl[r][c] = ' ';
					crumble[r][c] = -180;
				}
			}
			else if (crumble[r][c] < 0)
			{
				crumble[r][c] += 1;
				if (crumble[r][c] == 0)
				{
					bool inside = player_x < (c + 1) * cell_size && player_x + Pwidth > c * cell_size
						&& player_y < (r + 1) * cell_size && player_y + Pheight > r * cell_size;
					if (inside)
						crumble[r][c] = -1;
					else
						lvl[r][c] = 'C';
				}
			}
		}
	}
}

void update_vines(char** lvl, int** vine, float player_x, int Pwidth, float player_y, int Pheight, bool climbing, int height, int width, int cell_size)
{
	if (climbing)
	{
		int col = (int)(player_x + Pwidth / 2) / cell_size;
		int row = (int)(player_y + Pheight / 2) / cell_size;
		if (row >= 0 && row < height && col >= 0 && col < width && lvl[row][col] == 'Y' && vine[row][col] == 0)
			vine[row][col] = 1;
	}

	for (int r = 0; r < height; r += 1)
	{
		for (int c = 0; c < width; c += 1)
		{
			if (vine[r][c] > 0)
			{
				vine[r][c] += 1;
				if (vine[r][c] >= 90)
				{
					lvl[r][c] = ' ';
					vine[r][c] = -240;
				}
			}
			else if (vine[r][c] < 0)
			{
				vine[r][c] += 1;
				if (vine[r][c] == 0)
					lvl[r][c] = 'Y';
			}
		}
	}
}

void swing_vine(char** lvl, bool& swinging, float& anchor_x, float& base_y, float& vine_len, float& swing_dx, int& swing_frames, float& player_x, float& player_y, float& velocityY, bool& facingRight, bool climbing, int Pwidth, int Pheight, int height, int width, int cell_size)
{
	bool up = Keyboard::isKeyPressed(Keyboard::Up);
	bool down = Keyboard::isKeyPressed(Keyboard::Down);
	bool left = Keyboard::isKeyPressed(Keyboard::Left);
	bool right = Keyboard::isKeyPressed(Keyboard::Right);
	bool jump = Keyboard::isKeyPressed(Keyboard::Space);

	if (!swinging)
	{
		if (!up || climbing)
			return;

		float center_x = player_x + Pwidth / 2;
		int col = (int)center_x / cell_size;
		int found_row = -1;
		if (col >= 0 && col < width)
		{
			for (float y = player_y + 4; y < player_y + Pheight && found_row < 0; y += 16)
			{
				int row = (int)y / cell_size;
				if (row >= 0 && row < height && lvl[row][col] == 'Z')
					found_row = row;
			}
		}
		if (found_row < 0)
			return;

		int r1 = found_row;
		int r2 = found_row;
		while (r1 > 0 && lvl[r1 - 1][col] == 'Z')
			r1 -= 1;
		while (r2 < height - 1 && lvl[r2 + 1][col] == 'Z')
			r2 += 1;

		anchor_x = col * cell_size + cell_size / 2;
		vine_len = (r2 + 1 - r1) * cell_size;
		base_y = (r2 + 1) * cell_size - Pheight;
		swing_dx = center_x - anchor_x;
		if (swing_dx > 128)
			swing_dx = 128;
		if (swing_dx < -128)
			swing_dx = -128;
		swing_frames = 0;
		swinging = true;
		velocityY = 0;
	}

	swing_frames += 1;
	float limit = (vine_len * 0.9 < 128) ? (vine_len * 0.9) : 128;

	if ((jump || down) && swing_frames > 20)
	{
		swinging = false;
		velocityY = -8;
		return;
	}

	if (left)
	{
		swing_dx -= 4;
		facingRight = false;
	}
	else if (right)
	{
		swing_dx += 4;
		facingRight = true;
	}
	else if (swing_dx > 1)
	{
		swing_dx -= 1;
	}
	else if (swing_dx < -1)
	{
		swing_dx += 1;
	}

	if (swing_dx > limit)
		swing_dx = limit;
	if (swing_dx < -limit)
		swing_dx = -limit;

	float rise = vine_len - sqrt(vine_len * vine_len - swing_dx * swing_dx);
	player_x = anchor_x + swing_dx - Pwidth / 2;
	player_y = base_y - rise;

	if ((swing_dx >= limit || swing_dx <= -limit) && swing_frames > 5)
	{
		swinging = false;
		velocityY = -4;
	}
}

// ---------------------------------------------------------------
// ENEMIES AND ENEMY SHOTS
// Types: 0 crawler, 1 jumper, 2 insect, 3 leopard,
//        4 shooter, 5 tribal warrior, 6 leaping fish
// ---------------------------------------------------------------

int enemy_width(int type)
{
	const int w[7] = { 48, 40, 78, 64, 40, 48, 32 };
	return w[type];
}

int enemy_height(int type)
{
	const int h[7] = { 32, 40, 48, 32, 56, 88, 40 };
	return h[type];
}

int enemy_points(int type)
{
	const int pts[7] = { 50, 75, 75, 100, 100, 125, 100 };
	return pts[type];
}

int enemy_damage(int type)
{
	if (type == 3 || type == 5 || type == 6)
		return 15;
	return 10;
}

// Lets an enemy step into an adjacent screen if the entry spot is clear
bool try_move_enemy_screen(int level, int i, float new_x, int en_screen[], float en_x[], float en_y[], int w, int h, int total_screens, int screen_width, char** temp_lvl, int height, int width, int cell_size)
{
	int next_screen = en_screen[i];
	float wrapped_x = new_x;

	if (new_x > screen_width - w && en_screen[i] < total_screens - 1)
	{
		next_screen = en_screen[i] + 1;
		wrapped_x = 0;
	}
	else if (new_x < 0 && en_screen[i] > 0)
	{
		next_screen = en_screen[i] - 1;
		wrapped_x = (float)(screen_width - w);
	}
	else
	{
		return false;
	}

	load_screen(temp_lvl, level, next_screen, height, width);
	bool blocked = is_solid(temp_lvl, wrapped_x, en_y[i], height, width, cell_size)
		|| is_solid(temp_lvl, wrapped_x + w - 1, en_y[i], height, width, cell_size)
		|| is_solid(temp_lvl, wrapped_x, en_y[i] + h - 1, height, width, cell_size)
		|| is_solid(temp_lvl, wrapped_x + w - 1, en_y[i] + h - 1, height, width, cell_size);

	if (blocked)
		return false;

	en_screen[i] = next_screen;
	en_x[i] = wrapped_x;
	return true;
}

int spawn_enemies(int level, int en_type[], int en_screen[], float en_x[], float en_y[], float en_vx[], float en_vy[], int en_dir[], int en_health[], bool en_alive[], bool en_ground[], int en_timer[], int en_wait[], long long& seed, int max_enemies, int total_screens, int screen_width, char** temp_lvl, int height, int width, int cell_size)
{
	int count[7] = { 0, 0, 0, 0, 0, 0, 0 };
	if (level == 1)
	{
		count[0] = 4;
		count[1] = 5;
		count[2] = 6;
	}
	else if (level == 2)
	{
		count[3] = 10;
		count[4] = 4;
		count[5] = 8;
	}
	else
	{
		count[6] = 10;
		count[5] = 8;
		count[3] = 10;
		count[2] = 7;
		count[1] = 5;
	}

	// Build a flat list of enemy types for this level and shuffle it
	int pool[40];
	int total_to_spawn = 0;
	for (int type = 0; type < 7; type += 1)
	{
		for (int k = 0; k < count[type] && total_to_spawn < max_enemies; k += 1)
		{
			pool[total_to_spawn] = type;
			total_to_spawn += 1;
		}
	}
	for (int i = total_to_spawn - 1; i > 0; i -= 1)
	{
		int j = random_number(seed, i + 1);
		int temp = pool[i];
		pool[i] = pool[j];
		pool[j] = temp;
	}

	const int shooter_screen[4] = { 1, 2, 3, 4 };
	const int shooter_col[4] = { 8, 9, 13, 9 };
	const int shooter_row[4] = { 8, 7, 5, 7 };
	const int fish_screen[10] = { 0, 0, 0, 0, 0, 3, 3, 3, 3, 3 };
	const int fish_col[10] = { 5, 7, 9, 11, 12, 6, 7, 9, 10, 11 };

	for (int i = 0; i < max_enemies; i += 1)
	{
		en_alive[i] = false;
		en_screen[i] = -1;
		en_type[i] = 0;
		en_dir[i] = 0;
		en_timer[i] = 0;
		en_wait[i] = 0;
		en_x[i] = 0;
		en_y[i] = 0;
		en_vx[i] = 0;
		en_vy[i] = 0;
		en_health[i] = 10;
		en_ground[i] = true;
	}

	int shooters = 0;
	int fish = 0;

	for (int i = 0; i < total_to_spawn; i += 1)
	{
		int type = pool[i];
		int w = enemy_width(type);
		int h = enemy_height(type);

		en_type[i] = type;
		en_alive[i] = true;
		en_ground[i] = true;
		en_health[i] = (type == 5) ? 20 : 10;
		en_dir[i] = (random_number(seed, 2) == 0) ? 1 : -1;
		en_timer[i] = (type == 1) ? (10 + random_number(seed, 20)) : (40 + random_number(seed, 40));

		if (type == 2)
		{
			en_screen[i] = random_number(seed, total_screens);
			en_x[i] = 200 + random_number(seed, screen_width - 400);
			en_vy[i] = 500 + random_number(seed, 100);
			en_y[i] = en_vy[i];
			en_timer[i] = random_number(seed, 90);
			en_ground[i] = false;
		}
		else if (type == 4)
		{
			int s = shooters % 4;
			shooters += 1;
			en_screen[i] = shooter_screen[s];
			en_x[i] = shooter_col[s] * cell_size + (cell_size - w) / 2;
			en_y[i] = shooter_row[s] * cell_size - h;
			en_timer[i] = 60 + random_number(seed, 60);
		}
		else if (type == 6)
		{
			int f = fish % 10;
			fish += 1;
			en_screen[i] = fish_screen[f];
			en_x[i] = fish_col[f] * cell_size + (cell_size - w) / 2;
			en_y[i] = 790;
			en_timer[i] = 40 + random_number(seed, 120);
		}
		else
		{
			bool found = false;
			for (int attempt = 0; attempt < 120 && !found; attempt += 1)
			{
				int screen = random_number(seed, total_screens);
				int col = 2 + random_number(seed, width - 4);
				if (screen == 0 && col < 6)
					continue;

				load_screen(temp_lvl, level, screen, height, width);
				int row = pick_ground_row(temp_lvl, col, height, seed);
				if (row >= 0)
				{
					found = true;
					en_screen[i] = screen;
					en_x[i] = col * cell_size + (cell_size - w) / 2;
					en_y[i] = row * cell_size - h;
				}
			}
			if (!found)
			{
				en_screen[i] = total_screens - 1;
				en_x[i] = 5 * cell_size;
				en_y[i] = 11 * cell_size - h;
			}
		}
	}

	if (level == 1)
	{
		for (int i = 0; i < total_to_spawn; i += 1)
		{
			en_alive[i] = false;
			en_wait[i] = 1 + i * 120;
		}
	}
	return total_to_spawn;
}

// Returns 0 = moved, 1 = hit wall/edge, 2 = falling
int walk_enemy(int level, char** lvl, int i, float en_x[], float en_y[], int en_screen[], int en_dir[], bool en_alive[], int w, int h, float speed, int total_screens, int screen_width, char** temp_lvl, int height, int width, int cell_size)
{
	bool supported = is_solid(lvl, en_x[i] + 4, en_y[i] + h + 1, height, width, cell_size)
		|| is_solid(lvl, en_x[i] + w - 5, en_y[i] + h + 1, height, width, cell_size);
	if (!supported)
	{
		en_y[i] += 6;
		if (en_y[i] + h >= height * cell_size - 1)
			en_alive[i] = false;
		return 2;
	}

	float new_x = en_x[i] + en_dir[i] * speed;
	if (new_x < 0 || new_x > screen_width - w)
	{
		if (try_move_enemy_screen(level, i, new_x, en_screen, en_x, en_y, w, h, total_screens, screen_width, temp_lvl, height, width, cell_size))
			return 0;
		return 1;
	}

	float lead_x = (en_dir[i] > 0) ? (new_x + w - 1) : new_x;
	bool blocked = is_solid(lvl, lead_x, en_y[i] + h / 2, height, width, cell_size)
		|| !is_solid(lvl, lead_x, en_y[i] + h + 1, height, width, cell_size);

	if (blocked)
		return 1;

	en_x[i] = new_x;
	return 0;
}

void enemy_physics(int level, char** lvl, int i, float en_x[], float en_y[], float en_vx[], float en_vy[], int en_screen[], bool en_alive[], bool en_ground[], int w, int h, float gravity, int total_screens, int screen_width, char** temp_lvl, int height, int width, int cell_size)
{
	if (en_vx[i] != 0)
	{
		float new_x = en_x[i] + en_vx[i];
		if (new_x < 0 || new_x > screen_width - w)
		{
			if (!try_move_enemy_screen(level, i, new_x, en_screen, en_x, en_y, w, h, total_screens, screen_width, temp_lvl, height, width, cell_size))
				en_vx[i] = 0;
		}
		else
		{
			float lead_x = (en_vx[i] > 0) ? (new_x + w - 1) : new_x;
			if (is_solid(lvl, lead_x, en_y[i] + 2, height, width, cell_size)
				|| is_solid(lvl, lead_x, en_y[i] + h - 2, height, width, cell_size))
				en_vx[i] = 0;
			else
				en_x[i] = new_x;
		}
	}

	en_vy[i] += gravity;
	if (en_vy[i] > 16)
		en_vy[i] = 16;
	float new_y = en_y[i] + en_vy[i];

	if (en_vy[i] >= 0)
	{
		float feet_y = new_y + h;
		if (is_solid(lvl, en_x[i] + 2, feet_y, height, width, cell_size)
			|| is_solid(lvl, en_x[i] + w - 3, feet_y, height, width, cell_size))
		{
			en_y[i] = ((int)feet_y / cell_size) * cell_size - h;
			en_vy[i] = 0;
			en_vx[i] = 0;
			en_ground[i] = true;
		}
		else
		{
			en_y[i] = new_y;
			en_ground[i] = false;
		}
	}
	else
	{
		en_ground[i] = false;
		if (new_y < 0 || is_solid(lvl, en_x[i] + 2, new_y, height, width, cell_size)
			|| is_solid(lvl, en_x[i] + w - 3, new_y, height, width, cell_size))
		{
			en_vy[i] = 0;
		}
		else
		{
			en_y[i] = new_y;
		}
	}

	if (en_y[i] + h >= height * cell_size - 1)
		en_alive[i] = false;
}

void update_enemies(int level, char** lvl, int current_screen, float player_x, float player_y, int Pheight, int en_type[], int en_screen[], float en_x[], float en_y[], float en_vx[], float en_vy[], int en_dir[], bool en_alive[], bool en_ground[], int en_timer[], long long& seed, int max_enemies, float gravity, int total_screens, int screen_width, char** temp_lvl, int height, int width, int cell_size)
{
	for (int i = 0; i < max_enemies; i += 1)
	{
		if (!en_alive[i] || en_screen[i] != current_screen)
			continue;

		int type = en_type[i];
		int w = enemy_width(type);
		int h = enemy_height(type);
		float dx = player_x - en_x[i];
		int toward = (dx < 0) ? -1 : 1;
		if (dx < 0)
			dx = -dx;

		float level_gap = (player_y + Pheight) - (en_y[i] + h);
		if (level_gap < 0)
			level_gap = -level_gap;
		bool same_level = level_gap < 40;

		if (type == 0)
		{
			if (walk_enemy(level, lvl, i, en_x, en_y, en_screen, en_dir, en_alive, w, h, 2, total_screens, screen_width, temp_lvl, height, width, cell_size) == 1)
				en_dir[i] = -en_dir[i];
		}
		else if (type == 1)
		{
			enemy_physics(level, lvl, i, en_x, en_y, en_vx, en_vy, en_screen, en_alive, en_ground, w, h, gravity, total_screens, screen_width, temp_lvl, height, width, cell_size);
			if (en_alive[i] && en_ground[i])
			{
				en_timer[i] -= 1;
				if (en_timer[i] <= 0)
				{
					en_dir[i] = toward;
					en_vx[i] = en_dir[i] * 3.5;
					en_vy[i] = -13;
					en_ground[i] = false;
					en_timer[i] = 20 + random_number(seed, 25);
				}
			}
		}
		else if (type == 2)
		{
			float new_x = en_x[i] + en_dir[i] * 2;
			if (new_x < 0 || new_x > screen_width - w)
			{
				if (!try_move_enemy_screen(level, i, new_x, en_screen, en_x, en_y, w, h, total_screens, screen_width, temp_lvl, height, width, cell_size))
					en_dir[i] = -en_dir[i];
			}
			else
			{
				en_x[i] = new_x;
			}
			en_timer[i] += 1;
			en_y[i] = en_vy[i] + 60 * sin(en_timer[i] * 6.2832 / 90);
		}
		else if (type == 3)
		{
			enemy_physics(level, lvl, i, en_x, en_y, en_vx, en_vy, en_screen, en_alive, en_ground, w, h, gravity, total_screens, screen_width, temp_lvl, height, width, cell_size);
			if (en_alive[i] && en_ground[i])
			{
				if (en_timer[i] > 0)
					en_timer[i] -= 1;
				bool near_player = same_level && dx < 6 * cell_size;
				float speed = near_player ? 5 : 2;
				if (near_player)
					en_dir[i] = toward;

				if (near_player && dx < 3 * cell_size && en_timer[i] <= 0)
				{
					en_vx[i] = 7 * toward;
					en_vy[i] = -12;
					en_ground[i] = false;
					en_timer[i] = 90;
				}
				else if (walk_enemy(level, lvl, i, en_x, en_y, en_screen, en_dir, en_alive, w, h, speed, total_screens, screen_width, temp_lvl, height, width, cell_size) == 1 && !near_player)
				{
					en_dir[i] = -en_dir[i];
				}
			}
		}
		else if (type == 4)
		{
			en_dir[i] = toward;
		}
		else if (type == 5)
		{
			bool charge = same_level && dx < 4 * cell_size;
			if (charge)
				en_dir[i] = toward;
			float speed = charge ? 3 : 1.5;
			if (walk_enemy(level, lvl, i, en_x, en_y, en_screen, en_dir, en_alive, w, h, speed, total_screens, screen_width, temp_lvl, height, width, cell_size) == 1 && !charge)
				en_dir[i] = -en_dir[i];
		}
		else if (type == 6)
		{
			en_dir[i] = toward;
			if (en_ground[i])
			{
				en_timer[i] -= 1;
				if (en_timer[i] <= 0)
				{
					en_ground[i] = false;
					en_vy[i] = -16;
					en_vx[i] = 0;
				}
			}
			else
			{
				en_y[i] += en_vy[i];
				en_vy[i] += 0.8;
				if (en_y[i] >= 790)
				{
					en_y[i] = 790;
					en_vy[i] = 0;
					en_ground[i] = true;
					en_timer[i] = 80 + random_number(seed, 80);
				}
			}
		}
	}
}

void apply_damage(int i, int damage, int en_type[], int en_health[], bool en_alive[], int& score)
{
	en_health[i] -= damage;
	if (en_health[i] <= 0)
	{
		en_alive[i] = false;
		score += enemy_points(en_type[i]);
	}
}

bool hit_enemies(int current_screen, int en_type[], int en_screen[], float en_x[], float en_y[], int en_health[], bool en_alive[], int max_enemies, float rx, float ry, float rw, float rh, int damage, int& score)
{
	bool hit = false;
	for (int i = 0; i < max_enemies; i += 1)
	{
		if (en_alive[i] && en_screen[i] == current_screen
			&& rects_overlap(rx, ry, rw, rh, en_x[i], en_y[i], enemy_width(en_type[i]), enemy_height(en_type[i])))
		{
			hit = true;
			apply_damage(i, damage, en_type, en_health, en_alive, score);
		}
	}
	return hit;
}

bool whip_hit_enemies(int current_screen, int en_type[], int en_screen[], float en_x[], float en_y[], int en_health[], bool en_alive[], bool whip_hit[], int max_enemies, float rx, float ry, float rw, float rh, int damage, int& score)
{
	bool hit = false;
	for (int i = 0; i < max_enemies; i += 1)
	{
		if (en_alive[i] && en_screen[i] == current_screen && !whip_hit[i]
			&& rects_overlap(rx, ry, rw, rh, en_x[i], en_y[i], enemy_width(en_type[i]), enemy_height(en_type[i])))
		{
			hit = true;
			whip_hit[i] = true;
			apply_damage(i, damage, en_type, en_health, en_alive, score);
		}
	}
	return hit;
}

bool bullet_hit_enemies(int current_screen, int en_type[], int en_screen[], float en_x[], float en_y[], int en_health[], bool en_alive[], int max_enemies, float rx, float ry, float rw, float rh, int damage, int& score)
{
	for (int i = 0; i < max_enemies; i += 1)
	{
		if (en_alive[i] && en_screen[i] == current_screen
			&& rects_overlap(rx, ry, rw, rh, en_x[i], en_y[i], enemy_width(en_type[i]), enemy_height(en_type[i])))
		{
			if (en_type[i] != 0 && en_type[i] != 1)
				apply_damage(i, damage, en_type, en_health, en_alive, score);
			return true;
		}
	}
	return false;
}

bool touching_enemy(int current_screen, int en_type[], int en_screen[], float en_x[], float en_y[], bool en_alive[], int max_enemies, float rx, float ry, float rw, float rh)
{
	for (int i = 0; i < max_enemies; i += 1)
	{
		if (en_alive[i] && en_screen[i] == current_screen
			&& rects_overlap(rx, ry, rw, rh, en_x[i], en_y[i], enemy_width(en_type[i]), enemy_height(en_type[i])))
			return true;
	}
	return false;
}

int touching_index(int current_screen, int en_type[], int en_screen[], float en_x[], float en_y[], bool en_alive[], int max_enemies, float rx, float ry, float rw, float rh)
{
	int found = -1;
	for (int i = 0; i < max_enemies; i += 1)
	{
		if (en_alive[i] && en_screen[i] == current_screen
			&& rects_overlap(rx, ry, rw, rh, en_x[i], en_y[i], enemy_width(en_type[i]), enemy_height(en_type[i])))
		{
			if (found < 0 || enemy_damage(en_type[i]) > enemy_damage(en_type[found]))
				found = i;
		}
	}
	return found;
}

void draw_enemies(RenderWindow& window, Sprite enemySprite[], int current_screen, int en_type[], int en_screen[], float en_x[], float en_y[], int en_dir[], bool en_alive[], int max_enemies)
{
	for (int i = 0; i < max_enemies; i += 1)
	{
		if (en_alive[i] && en_screen[i] == current_screen)
		{
			int t = en_type[i];
			bool face_right = (t == 2) ? (en_dir[i] <= 0) : (en_dir[i] > 0);
			enemySprite[t].setScale(face_right ? 1 : -1, 1);
			enemySprite[t].setPosition(face_right ? en_x[i] : (en_x[i] + enemy_width(t)), en_y[i]);
			window.draw(enemySprite[t]);
		}
	}
}

void clear_shots(bool shot_active[], int max_shots)
{
	for (int i = 0; i < max_shots; i += 1)
		shot_active[i] = false;
}

void add_shot(float shot_x[], float shot_y[], float shot_vx[], int shot_kind[], bool shot_active[], int max_shots, float x, float y, float vx, int kind)
{
	for (int i = 0; i < max_shots; i += 1)
	{
		if (!shot_active[i])
		{
			shot_active[i] = true;
			shot_x[i] = x;
			shot_y[i] = y;
			shot_vx[i] = vx;
			shot_kind[i] = kind;
			return;
		}
	}
}

void enemy_fire(int current_screen, float player_x, int en_type[], int en_screen[], float en_x[], float en_y[], float en_vx[], float en_vy[], bool en_alive[], bool en_ground[], int en_timer[], int max_enemies, float shot_x[], float shot_y[], float shot_vx[], int shot_kind[], bool shot_active[], int max_shots)
{
	for (int i = 0; i < max_enemies; i += 1)
	{
		if (!en_alive[i] || en_screen[i] != current_screen)
			continue;
		int dir = (player_x < en_x[i]) ? -1 : 1;

		if (en_type[i] == 4)
		{
			en_timer[i] -= 1;
			if (en_timer[i] <= 0)
			{
				float x = (dir < 0) ? (en_x[i] - 24) : (en_x[i] + enemy_width(4));
				add_shot(shot_x, shot_y, shot_vx, shot_kind, shot_active, max_shots, x, en_y[i] + 24, 6 * dir, 0);
				en_timer[i] = 90;
			}
		}
		else if (en_type[i] == 6 && !en_ground[i] && en_vx[i] == 0 && en_vy[i] >= 0)
		{
			add_shot(shot_x, shot_y, shot_vx, shot_kind, shot_active, max_shots, en_x[i] + 8, en_y[i] + 8, 5 * dir, 1);
			en_vx[i] = 1;
		}
	}
}

void update_enemy_shots(char** lvl, float shot_x[], float shot_y[], float shot_vx[], int shot_kind[], bool shot_active[], int max_shots, int screen_width, int height, int width, int cell_size)
{
	for (int i = 0; i < max_shots; i += 1)
	{
		if (shot_active[i])
		{
			shot_x[i] += shot_vx[i];
			int w = (shot_kind[i] == 1) ? 16 : 24;
			int h = (shot_kind[i] == 1) ? 16 : 8;
			float lead_x = (shot_vx[i] > 0) ? (shot_x[i] + w) : shot_x[i];

			if (lead_x < 0 || lead_x >= screen_width || is_solid(lvl, lead_x, shot_y[i] + h / 2, height, width, cell_size))
				shot_active[i] = false;
		}
	}
}

void draw_enemy_shots(RenderWindow& window, Sprite shotSprite[], float shot_x[], float shot_y[], float shot_vx[], int shot_kind[], bool shot_active[], int max_shots)
{
	for (int i = 0; i < max_shots; i += 1)
	{
		if (shot_active[i])
		{
			int k = shot_kind[i];
			bool normal = (shot_vx[i] > 0 || k == 1);
			shotSprite[k].setScale(normal ? 1 : -1, 1);
			shotSprite[k].setPosition(normal ? shot_x[i] : (shot_x[i] + 24), shot_y[i]);
			window.draw(shotSprite[k]);
		}
	}
}

// ---------------------------------------------------------------
// WEAPONS AND PROJECTILES
// 1 = whip, 2 = magnum, 3 = grenade
// ---------------------------------------------------------------

void clear_player_projectiles(bool bullet_active[], int max_bullets, bool grenade_active[], int max_grenades)
{
	for (int i = 0; i < max_bullets; i += 1)
		bullet_active[i] = false;
	for (int i = 0; i < max_grenades; i += 1)
		grenade_active[i] = false;
}

void switch_weapon(int& weapon)
{
	if (Keyboard::isKeyPressed(Keyboard::Num1))
		weapon = 1;
	if (Keyboard::isKeyPressed(Keyboard::Num2))
		weapon = 2;
	if (Keyboard::isKeyPressed(Keyboard::Num3))
		weapon = 3;
}

void fire_weapon(int weapon, bool& prev_fire, int& magnum_ammo, int& grenade_ammo, int& whip_timer, float bullet_x[], float bullet_y[], float bullet_dir[], bool bullet_active[], int max_bullets, float grenade_x[], float grenade_y[], float grenade_vx[], float grenade_vy[], bool grenade_active[], int max_grenades, float player_x, float player_y, bool facingRight, int Pwidth, int Pheight)
{
	bool fire = Keyboard::isKeyPressed(Keyboard::X);
	if (fire && !prev_fire)
	{
		if (weapon == 1 && whip_timer == 0)
		{
			whip_timer = 12;
		}
		else if (weapon == 2 && magnum_ammo > 0)
		{
			for (int i = 0; i < max_bullets; i += 1)
			{
				if (!bullet_active[i])
				{
					bullet_active[i] = true;
					bullet_y[i] = player_y + Pheight * 45 / 100;
					bullet_dir[i] = facingRight ? 1 : -1;
					bullet_x[i] = facingRight ? (player_x + Pwidth) : (player_x - 16);
					magnum_ammo -= 1;
					break;
				}
			}
		}
		else if (weapon == 3 && grenade_ammo > 0)
		{
			for (int i = 0; i < max_grenades; i += 1)
			{
				if (!grenade_active[i])
				{
					grenade_active[i] = true;
					grenade_x[i] = player_x + Pwidth / 2 - 8;
					grenade_y[i] = player_y + 36;
					grenade_vy[i] = -10;
					grenade_vx[i] = facingRight ? 9 : -9;
					grenade_ammo -= 1;
					break;
				}
			}
		}
	}
	prev_fire = fire;
}

void update_bullets(char** lvl, float bullet_x[], float bullet_y[], float bullet_dir[], bool bullet_active[], int max_bullets, float bullet_speed, int screen_width, int height, int width, int cell_size)
{
	for (int i = 0; i < max_bullets; i += 1)
	{
		if (bullet_active[i])
		{
			bullet_x[i] += bullet_dir[i] * bullet_speed;
			float hit_x = (bullet_dir[i] > 0) ? (bullet_x[i] + 16) : bullet_x[i];
			if (hit_x < 0 || hit_x >= screen_width || is_solid(lvl, hit_x, bullet_y[i] + 4, height, width, cell_size))
				bullet_active[i] = false;
		}
	}
}

void update_grenades(char** lvl, float grenade_x[], float grenade_y[], float grenade_vx[], float grenade_vy[], bool grenade_active[], int max_grenades, float gravity, int screen_width, int height, int width, int cell_size, int current_screen, int en_type[], int en_screen[], float en_x[], float en_y[], int en_health[], bool en_alive[], int max_enemies, int& score)
{
	for (int i = 0; i < max_grenades; i += 1)
	{
		if (grenade_active[i])
		{
			grenade_x[i] += grenade_vx[i];
			grenade_y[i] += grenade_vy[i];
			grenade_vy[i] += gravity;

			float cx = grenade_x[i] + 8;
			float cy = grenade_y[i] + 8;
			bool hit_enemy = touching_enemy(current_screen, en_type, en_screen, en_x, en_y, en_alive, max_enemies, grenade_x[i], grenade_y[i], 16, 16);

			if (cx < 0 || cx >= screen_width || is_solid(lvl, cx, cy, height, width, cell_size) || hit_enemy)
			{
				grenade_active[i] = false;
				hit_enemies(current_screen, en_type, en_screen, en_x, en_y, en_health, en_alive, max_enemies, cx - 100, cy - 100, 200, 200, 40, score);
			}
		}
	}
}

void draw_projectiles(RenderWindow& window, Sprite& bulletSprite, Sprite& grenadeSprite, float bullet_x[], float bullet_y[], bool bullet_active[], int max_bullets, float grenade_x[], float grenade_y[], bool grenade_active[], int max_grenades)
{
	for (int i = 0; i < max_bullets; i += 1)
	{
		if (bullet_active[i])
		{
			bulletSprite.setPosition(bullet_x[i], bullet_y[i]);
			window.draw(bulletSprite);
		}
	}
	for (int i = 0; i < max_grenades; i += 1)
	{
		if (grenade_active[i])
		{
			grenadeSprite.setPosition(grenade_x[i], grenade_y[i]);
			window.draw(grenadeSprite);
		}
	}
}

// ---------------------------------------------------------------
// PICKUPS, EXIT, DAMAGE & SCREENS
// ---------------------------------------------------------------

void add_pickup(int pk_kind[], int pk_screen[], float pk_x[], float pk_y[], bool pk_active[], int pk_timer[], int max_pickups, int kind, int screen, float x, float y, int timer)
{
	for (int i = 0; i < max_pickups; i += 1)
	{
		if (!pk_active[i])
		{
			pk_active[i] = true;
			pk_kind[i] = kind;
			pk_screen[i] = screen;
			pk_x[i] = x;
			pk_y[i] = y;
			pk_timer[i] = timer;
			return;
		}
	}
}

void place_level_pickups(int level, int pk_kind[], int pk_screen[], float pk_x[], float pk_y[], bool pk_active[], int pk_timer[], int max_pickups, int cell_size)
{
	for (int i = 0; i < max_pickups; i += 1)
		pk_active[i] = false;

	const int screens[3][5] = {
		{ 0, 2, 1, 1, 3 },
		{ 0, 2, 3, 1, 4 },
		{ 2, 1, 4, 3, 5 }
	};
	const int cols[3][5] = {
		{ 9,  9,  12, 8,  11 },
		{ 14, 14, 12, 2,  10 },
		{ 9,  9,  12, 14, 5 }
	};
	const int rows[3][5] = {
		{ 11, 11, 8, 10, 5 },
		{ 5,  10, 5, 11, 7 },
		{ 7,  4,  6, 11, 8 }
	};

	int idx = level - 1;
	for (int k = 0; k < 5; k += 1)
		add_pickup(pk_kind, pk_screen, pk_x, pk_y, pk_active, pk_timer, max_pickups, k, screens[idx][k], cols[idx][k] * cell_size + 16, rows[idx][k] * cell_size - 32, -1);
}

bool find_standable_spot(char** lvl, long long& seed, int height, int width, int cell_size, float& x, float& y)
{
	for (int attempt = 0; attempt < 40; attempt += 1)
	{
		int col = 2 + random_number(seed, width - 4);
		int row = pick_ground_row(lvl, col, height, seed);
		if (row >= 0)
		{
			x = col * cell_size + 16;
			y = row * cell_size - 32;
			return true;
		}
	}
	return false;
}

void update_pickups(int current_screen, float player_x, float player_y, int Pwidth, int Pheight, int pk_kind[], int pk_screen[], float pk_x[], float pk_y[], bool pk_active[], int pk_timer[], int max_pickups, int& magnum_ammo, int& grenade_ammo, int& health, int max_health, int& extra_hp, int& boost_timer, int& slow_timer, bool& double_jump_on, int& shield_timer)
{
	for (int i = 0; i < max_pickups; i += 1)
	{
		if (!pk_active[i])
			continue;

		if (pk_timer[i] > 0)
		{
			pk_timer[i] -= 1;
			if (pk_timer[i] == 0)
			{
				pk_active[i] = false;
				continue;
			}
		}

		if (pk_screen[i] == current_screen && rects_overlap(player_x, player_y, Pwidth, Pheight, pk_x[i], pk_y[i], 32, 32))
		{
			pk_active[i] = false;
			int kind = pk_kind[i];

			if (kind == 0)
			{
				magnum_ammo = 10;
				grenade_ammo = 3;
			}
			else if (kind == 1 && health < max_health)
			{
				health += 30;
				if (health > max_health)
					health = max_health;
			}
			else if (kind == 2)
			{
				boost_timer = 600;
			}
			else if (kind == 3)
			{
				slow_timer = 420;
			}
			else if (kind == 4)
			{
				double_jump_on = true;
			}
			else if (kind == 5)
			{
				int room = (max_health > health) ? (max_health - health) : 0;
				int heal = (100 > room) ? room : 100;
				health += heal;
				extra_hp += 100 - heal;
				if (extra_hp > 100)
					extra_hp = 100;
				shield_timer = 240;
			}
		}
	}
}

void draw_pickups(RenderWindow& window, Sprite pickupSprite[], int current_screen, int pk_kind[], int pk_screen[], float pk_x[], float pk_y[], bool pk_active[], int max_pickups)
{
	for (int i = 0; i < max_pickups; i += 1)
	{
		if (pk_active[i] && pk_screen[i] == current_screen)
		{
			int picture = (pk_kind[i] == 5) ? 1 : pk_kind[i];
			pickupSprite[picture].setPosition(pk_x[i], pk_y[i]);
			window.draw(pickupSprite[picture]);
		}
	}
}

bool touching_exit(char** lvl, float player_x, float player_y, int Pwidth, int Pheight, int height, int width, int cell_size)
{
	for (int r = 0; r < height; r += 1)
	{
		for (int c = 0; c < width; c += 1)
		{
			if (lvl[r][c] == 'E'
				&& rects_overlap(player_x, player_y, Pwidth, Pheight, c * cell_size, r * cell_size, cell_size, cell_size))
				return true;
		}
	}
	return false;
}

int reduced_damage(int amount, int shield_timer)
{
	if (shield_timer <= 0)
		return amount;
	return (amount / 4 < 1) ? 1 : (amount / 4);
}

bool check_screen_change(float& player_x, int& current_screen, int total_screens, int screen_width, int Pwidth)
{
	if (Keyboard::isKeyPressed(Keyboard::Right) && player_x >= screen_width - Pwidth && current_screen < total_screens - 1)
	{
		current_screen += 1;
		player_x = 0;
		return true;
	}
	if (Keyboard::isKeyPressed(Keyboard::Left) && player_x <= 0 && current_screen > 0)
	{
		current_screen -= 1;
		player_x = screen_width - Pwidth;
		return true;
	}
	return false;
}

// ---------------------------------------------------------------
// HUD AND PLAYER SPRITE RENDERING
// ---------------------------------------------------------------

void draw_hud_piece(RenderWindow& window, Sprite& hud, int tx, int ty, int tw, int th, int x, int y, float hud_x, float hud_y)
{
	hud.setTextureRect(IntRect(tx, ty, tw, th));
	hud.setScale(4, 4);
	hud.setPosition(hud_x + x * 4, hud_y + y * 4);
	window.draw(hud);
}

void draw_hud_text(RenderWindow& window, Sprite& hud, const char text[], int x, int y, float hud_x, float hud_y)
{
	for (int i = 0; text[i] != '\0'; i += 1)
	{
		char c = text[i];
		int tx = -1;
		int ty = 0;
		if (c >= '0' && c <= '9')
		{
			tx = (c - '0') * 8;
			ty = 24;
		}
		else if (c >= 'A' && c <= 'O')
		{
			tx = (c - 'A' + 1) * 8;
			ty = 32;
		}
		else if (c >= 'P' && c <= 'Z')
		{
			tx = (c - 'P') * 8;
			ty = 40;
		}
		else if (c == '-')
		{
			tx = 88;
			ty = 24;
		}

		if (tx >= 0)
			draw_hud_piece(window, hud, tx, ty, 8, 8, x + i * 8, y, hud_x, hud_y);
	}
}

void draw_hud_number(RenderWindow& window, Sprite& hud, int number, int x_end, int y, float hud_x, float hud_y)
{
	char text[12] = "";
	append_number(text, number);
	int length = 0;
	while (text[length] != '\0')
		length += 1;
	draw_hud_text(window, hud, text, x_end - length * 8, y, hud_x, hud_y);
}

void draw_hud(RenderWindow& window, Sprite& hud, Sprite& hudBack, int screen_width, int screen_height, int weapon, int magnum_ammo, int grenade_ammo, int health, int max_health, int time_left, int lives, int defeated, int score, int level)
{
	const int strip_height = 28 * 4;
	float hud_x = (screen_width - 256 * 4) / 2;
	float hud_y = screen_height - strip_height;

	hudBack.setScale(screen_width, strip_height);
	hudBack.setPosition(0, hud_y);
	window.draw(hudBack);

	const int left = 2;
	const int row1 = 3;
	const int row2 = 10;
	const int row3 = 17;

	draw_hud_text(window, hud, "SCORE", left, row1, hud_x, hud_y);
	draw_hud_piece(window, hud, 24, 16, 8, 8, left + 56, row1, hud_x, hud_y);
	draw_hud_number(window, hud, magnum_ammo, left + 80, row1, hud_x, hud_y);
	draw_hud_text(window, hud, "TIME", left + 88, row1, hud_x, hud_y);
	draw_hud_number(window, hud, time_left, left + 152, row1, hud_x, hud_y);
	draw_hud_text(window, hud, "P", left + 160, row1, hud_x, hud_y);
	draw_hud_number(window, hud, lives, left + 176, row1, hud_x, hud_y);
	draw_hud_piece(window, hud, 40, 16, 8, 8, left + 192, row1, hud_x, hud_y);
	draw_hud_number(window, hud, defeated, left + 216, row1, hud_x, hud_y);

	draw_hud_number(window, hud, score, left + 48, row2, hud_x, hud_y);
	draw_hud_piece(window, hud, 32, 16, 8, 8, left + 56, row2, hud_x, hud_y);
	draw_hud_number(window, hud, grenade_ammo, left + 80, row2, hud_x, hud_y);

	for (int k = 0; k < 3; k += 1)
	{
		int tx = k * 16 + ((weapon == k + 1) ? 48 : 0);
		draw_hud_piece(window, hud, tx, 112, 16, 16, left + 88 + k * 16, 10, hud_x, hud_y);
	}

	draw_hud_text(window, hud, "P", left + 144, row2, hud_x, hud_y);
	int filled = (health > 0) ? ((health * 20 + max_health - 1) / max_health) : 0;
	for (int i = 0; i < 20; i += 1)
		draw_hud_piece(window, hud, (i < filled) ? 64 : 80, 16, 4, 8, left + 152 + i * 4, row2, hud_x, hud_y);

	draw_hud_text(window, hud, "STAGE", left, row3, hud_x, hud_y);
	char stage[4] = { '2', '-', (char)('0' + level), '\0' };
	draw_hud_text(window, hud, stage, left + 56, row3, hud_x, hud_y);
	draw_hud_text(window, hud, "E", left + 144, row3, hud_x, hud_y);
}

void draw_centered_text(RenderWindow& window, Sprite& hud, const char text[], int y, int screen_width)
{
	int length = 0;
	while (text[length] != '\0')
		length += 1;
	draw_hud_text(window, hud, text, 0, 0, (screen_width - length * 32) / 2, y);
}

void draw_end_screen(RenderWindow& window, Sprite& hud, int screen_width, bool won, int score)
{
	draw_centered_text(window, hud, won ? "YOU WIN" : "GAME OVER", 280, screen_width);
	char line[40] = "";
	append_text(line, "SCORE ");
	append_number(line, score);
	draw_centered_text(window, hud, line, 380, screen_width);
	draw_centered_text(window, hud, "PRESS R TO PLAY AGAIN", 480, screen_width);
	draw_centered_text(window, hud, "PRESS ESCAPE TO QUIT", 540, screen_width);
}

void draw_player(RenderWindow& window, Sprite& sheet, float player_x, float player_y, bool facingRight, bool ducking, bool climbing, bool onGround, bool moving, bool climb_moving, float velocityY, int anim_counter, int whip_timer, int shoot_timer, int hurt_timer)
{
	int col = 0;
	int y = 0;
	int cell_h = 32;

	if (ducking)
	{
		y = 64;
		cell_h = 16;
		if (hurt_timer > 45)
			col = 2;
		else if (whip_timer > 0 || shoot_timer > 0)
			col = 1;
	}
	else if (hurt_timer > 45)
	{
		y = 32;
		col = 4;
	}
	else if (climbing)
	{
		y = 32;
		col = climb_moving ? (2 + (anim_counter / 8) % 2) : 2;
	}
	else if (whip_timer > 0)
	{
		y = 32;
		if (whip_timer > 6)
			col = 5;
		else if (whip_timer > 2)
			col = 6;
		else
			col = 7;
	}
	else if (shoot_timer > 0)
	{
		y = 32;
		col = 6;
	}
	else if (!onGround)
	{
		y = 32;
		col = (velocityY >= 0) ? 1 : 0;
	}
	else if (moving)
	{
		col = 1 + (anim_counter / 4) % 6;
	}

	sheet.setTextureRect(IntRect(col * 18, y, 18, cell_h));
	sheet.setScale(facingRight ? 3 : -3, 3);
	sheet.setPosition(facingRight ? player_x : (player_x + 54), player_y);
	window.draw(sheet);
}

// ---------------------------------------------------------------
// MAIN GAME LOOP
// ---------------------------------------------------------------

int main()
{
	const int screen_x = 1136;
	const int screen_y = 896;
	RenderWindow window(VideoMode(screen_x, screen_y), "VICE: Project Doom");
	window.setVerticalSyncEnabled(true);
	window.setFramerateLimit(60);

	const int cell_size = 64;
	const int height = 14;
	const int width = 18;
	const int max_screens = 6;
	int level = 1;
	int total_screens = 4;
	int current_screen = 0;

	Texture bgTexture[3];
	Sprite bgSprite;
	const char* bg_file[3] = { "Data/bg.png", "Data/bg_port.png", "Data/bg_jungle.png" };
	for (int i = 0; i < 3; i += 1)
	{
		if (!bgTexture[i].loadFromFile(bg_file[i]))
		{
			cout << "Could not load " << bg_file[i] << endl;
			return 1;
		}
	}
	bgSprite.setTexture(bgTexture[0]);
	bgSprite.setPosition(0, 0);

	const int num_tiles = 14;
	Texture tileTexture[num_tiles];
	Sprite tileSprite[num_tiles];
	const char* tile_file[num_tiles] = {
		"Data/block1.png", "Data/girder_h.png", "Data/girder_v.png", "Data/girder_crumble.png",
		"Data/container.png", "Data/mesh.png", "Data/rock.png", "Data/girder_hazard.png",
		"Data/ladder.png", "Data/exit.png", "Data/vine.png", "Data/vine_swing.png",
		"Data/water.png", "Data/waterfall.png"
	};
	for (int i = 0; i < num_tiles; i += 1)
	{
		if (!tileTexture[i].loadFromFile(tile_file[i]))
		{
			cout << "Could not load " << tile_file[i] << endl;
			return 1;
		}
		tileSprite[i].setTexture(tileTexture[i]);
	}

	Music lvlMusic;
	if (!lvlMusic.openFromFile("Data/mus.ogg"))
		cout << "Could not load Data/mus.ogg (game will run without music)" << endl;
	lvlMusic.setVolume(20);
	lvlMusic.play();
	lvlMusic.setLoop(true);

	float player_x = 100;
	float player_y = 500;
	float safe_x = 100;
	float safe_y = 608;
	int safe_screen = 0;

	const float gravity = 1;
	const float speed = 5;
	const float jump_speed = -18;
	const float climb_speed = 4;
	const float terminal_velocity = 20;
	const int stand_height = 96;
	const int duck_height = 48;
	const int player_width = 54;
	int player_height = stand_height;

	bool onGround = false;
	bool facingRight = true;
	bool ducking = false;
	bool climbing = false;
	float velocityY = 0;

	bool double_jump_on = false;
	bool used_double = false;
	bool jump_prev = false;
	bool swinging = false;
	float jump_energy = 100;
	float jump_cost = 0;
	float swing_anchor_x = 0;
	float swing_base_y = 0;
	float swing_len = 0;
	float swing_dx = 0;
	int swing_frames = 0;

	int weapon = 1;
	int magnum_ammo = 10;
	int grenade_ammo = 3;
	int whip_timer = 0;
	bool prev_fire = false;
	int health = 100;
	int extra_hp = 0;
	int boost_timer = 0;
	int slow_timer = 0;
	int shield_timer = 0;
	const int max_health = 100;

	const int max_bullets = 10;
	const int max_grenades = 3;
	float bullet_x[max_bullets];
	float bullet_y[max_bullets];
	float bullet_dir[max_bullets];
	bool bullet_active[max_bullets] = { false };
	float grenade_x[max_grenades];
	float grenade_y[max_grenades];
	float grenade_vx[max_grenades];
	float grenade_vy[max_grenades];
	bool grenade_active[max_grenades] = { false };

	Texture bulletTexture, grenadeTexture, whipTexture, hudTexture, hudBackTexture;
	Sprite bulletSprite, grenadeSprite, whipSprite, hud, hudBack;
	if (!bulletTexture.loadFromFile("Data/bullet.png")
		|| !grenadeTexture.loadFromFile("Data/grenade.png")
		|| !whipTexture.loadFromFile("Data/whip.png")
		|| !hudTexture.loadFromFile("Data/hud_sheet.png")
		|| !hudBackTexture.loadFromFile("Data/hud_bg.png"))
	{
		cout << "Could not load a weapon or HUD image from Data/" << endl;
		return 1;
	}
	bulletSprite.setTexture(bulletTexture);
	grenadeSprite.setTexture(grenadeTexture);
	whipSprite.setTexture(whipTexture);
	hud.setTexture(hudTexture);
	hudBack.setTexture(hudBackTexture);

	int time_left = 300;
	int time_frames = 0;
	int level_frames = 0;

	const int max_enemies = 40;
	int en_type[max_enemies];
	int en_screen[max_enemies];
	int en_dir[max_enemies];
	int en_health[max_enemies];
	int en_timer[max_enemies];
	int en_wait[max_enemies];
	float en_x[max_enemies];
	float en_y[max_enemies];
	float en_vx[max_enemies];
	float en_vy[max_enemies];
	bool en_alive[max_enemies];
	bool en_ground[max_enemies];
	bool was_alive[max_enemies];
	bool whip_hit[max_enemies] = { false };
	int en_total = 0;
	int defeated = 0;

	const int max_shots = 12;
	float shot_x[max_shots];
	float shot_y[max_shots];
	float shot_vx[max_shots];
	int shot_kind[max_shots];
	bool shot_active[max_shots];
	clear_shots(shot_active, max_shots);

	const int max_pickups = 16;
	int pk_kind[max_pickups];
	int pk_screen[max_pickups];
	int pk_timer[max_pickups];
	float pk_x[max_pickups];
	float pk_y[max_pickups];
	bool pk_active[max_pickups] = { false };
	int regen_wait = 1500;

	int score = 0;
	int deaths = 0;
	int hurt_timer = 0;
	int game_state = 0;
	int level_start_score = 0;
	bool new_level = true;
	bool respawn = false;

	Texture enemyTexture[7], pickupTexture[5], shotTexture[2];
	Sprite enemySprite[7], pickupSprite[5], shotSprite[2];
	const char* enemy_file[7] = {
		"Data/crawler.png", "Data/jumper.png", "Data/insect.png",
		"Data/leopard.png", "Data/shooter.png", "Data/tribal.png", "Data/fish.png"
	};
	const char* pickup_file[5] = {
		"Data/pickup_ammo.png", "Data/pickup_health.png", "Data/pickup_boost.png",
		"Data/pickup_time.png", "Data/pickup_doublejump.png"
	};
	const char* shot_file[2] = { "Data/bolt.png", "Data/fireball.png" };

	for (int i = 0; i < 7; i += 1)
	{
		if (!enemyTexture[i].loadFromFile(enemy_file[i]))
		{
			cout << "Could not load " << enemy_file[i] << endl;
			return 1;
		}
		enemySprite[i].setTexture(enemyTexture[i]);
	}
	for (int i = 0; i < 5; i += 1)
	{
		if (!pickupTexture[i].loadFromFile(pickup_file[i]))
		{
			cout << "Could not load " << pickup_file[i] << endl;
			return 1;
		}
		pickupSprite[i].setTexture(pickupTexture[i]);
	}
	for (int i = 0; i < 2; i += 1)
	{
		if (!shotTexture[i].loadFromFile(shot_file[i]))
		{
			cout << "Could not load " << shot_file[i] << endl;
			return 1;
		}
		shotSprite[i].setTexture(shotTexture[i]);
	}

	Texture playerSheetTexture;
	Sprite playerSheet;
	if (!playerSheetTexture.loadFromFile("Data/player_sheet.png"))
	{
		cout << "Could not load Data/player_sheet.png" << endl;
		return 1;
	}
	playerSheet.setTexture(playerSheetTexture);
	int anim_counter = 0;
	int shoot_timer = 0;
	bool moving = false;
	bool climb_moving = false;
	long long seed = time(0);

	int crumble_screens[max_screens][14][18];
	int vine_screens[max_screens][14][18];

	char** temp_lvl = new char* [height];
	char** lvl = new char* [height];
	int** crumble = new int* [height];
	int** vine = new int* [height];
	for (int i = 0; i < height; i += 1)
	{
		temp_lvl[i] = new char[width];
		lvl[i] = new char[width];
		crumble[i] = new int[width];
		vine[i] = new int[width];
	}

	Event ev;
	bool running = true;
	while (running)
	{
		while (window.pollEvent(ev))
		{
			if (ev.type == Event::Closed)
				running = false;
		}

		if (Keyboard::isKeyPressed(Keyboard::Escape))
			running = false;
		if (!running)
		{
			window.close();
			break;
		}

		if (game_state != 0)
		{
			if (Keyboard::isKeyPressed(Keyboard::R))
			{
				level = 1;
				score = 0;
				deaths = 0;
				extra_hp = 0;
				game_state = 0;
				health = max_health;
				new_level = true;
				respawn = false;
			}
			window.clear();
			draw_end_screen(window, hud, screen_x, game_state == 2, score);
			window.display();
			continue;
		}

		if (new_level)
		{
			new_level = false;
			if (level == 1)
				total_screens = 4;
			else if (level == 2)
				total_screens = 5;
			else
				total_screens = 6;

			current_screen = 0;
			bgSprite.setTexture(bgTexture[level - 1]);
			init_level_tile_states(crumble_screens, vine_screens, total_screens, height, width);

			en_total = spawn_enemies(level, en_type, en_screen, en_x, en_y, en_vx, en_vy, en_dir, en_health, en_alive, en_ground, en_timer, en_wait, seed, max_enemies, total_screens, screen_x, temp_lvl, height, width, cell_size);
			for (int i = 0; i < max_enemies; i += 1)
			{
				was_alive[i] = en_alive[i];
				whip_hit[i] = false;
			}
			defeated = 0;

			clear_shots(shot_active, max_shots);
			clear_player_projectiles(bullet_active, max_bullets, grenade_active, max_grenades);
			place_level_pickups(level, pk_kind, pk_screen, pk_x, pk_y, pk_active, pk_timer, max_pickups, cell_size);
			regen_wait = 1500;

			magnum_ammo = 10;
			grenade_ammo = 3;
			boost_timer = 0;
			slow_timer = 0;
			shield_timer = 0;
			whip_timer = 0;
			double_jump_on = false;
			used_double = false;
			jump_energy = 100;
			jump_cost = 0;

			player_x = 100;
			safe_x = 100;
			player_y = 500;
			safe_y = 608;
			safe_screen = 0;
			velocityY = 0;
			onGround = false;
			climbing = false;
			ducking = false;
			swinging = false;
			player_height = stand_height;
			hurt_timer = 0;

			if (respawn)
			{
				hurt_timer = 60;
				score = level_start_score;
				respawn = false;
			}
			else
			{
				level_start_score = score;
			}

			time_left = 300;
			time_frames = 0;
			level_frames = 0;
			enter_screen(lvl, crumble, vine, crumble_screens, vine_screens, level, current_screen, height, width);
		}

		level_frames += 1;
		anim_counter += 1;

		for (int i = 0; i < en_total; i += 1)
		{
			if (en_wait[i] > 0)
			{
				en_wait[i] -= 1;
				if (en_wait[i] == 0)
				{
					en_alive[i] = true;
					was_alive[i] = true;
				}
			}
		}

		float old_x = player_x;
		float old_y = player_y;
		bool was_ground = onGround;

		swing_vine(lvl, swinging, swing_anchor_x, swing_base_y, swing_len, swing_dx, swing_frames, player_x, player_y, velocityY, facingRight, climbing, player_width, player_height, height, width, cell_size);
		if (swinging)
		{
			onGround = false;
		}
		else
		{
			player_input(lvl, player_x, player_y, velocityY, onGround, facingRight, ducking, climbing, player_height, player_width, stand_height, duck_height, speed, jump_speed, climb_speed, screen_x, cell_size, height, width);
			if (!climbing)
				player_gravity(lvl, velocityY, onGround, gravity, terminal_velocity, player_x, player_y, cell_size, height, width, player_height, player_width);
		}

		bool jump_now = Keyboard::isKeyPressed(Keyboard::Space);
		if (onGround || climbing || swinging)
			used_double = false;
		if (jump_energy < 100)
			jump_energy += 0.4;
		if (jump_cost > 0)
			jump_cost -= 0.05;
		if (jump_now && !jump_prev && !was_ground && !onGround && !climbing && !swinging
			&& double_jump_on && !used_double && jump_energy >= jump_cost)
		{
			velocityY = jump_speed;
			used_double = true;
			jump_energy -= jump_cost;
			jump_cost += 20;
			if (jump_cost > 100)
				jump_cost = 100;
		}
		jump_prev = jump_now;

		update_crumbling(lvl, crumble, player_x, player_y, player_height, player_width, onGround, height, width, cell_size);
		update_vines(lvl, vine, player_x, player_width, player_y, player_height, climbing, height, width, cell_size);
		save_screen_tile_states(crumble_screens, vine_screens, crumble, vine, current_screen, height, width);

		if (climbing && !is_ladder(lvl, player_x + player_width / 2, player_y + player_height / 2, height, width, cell_size)
			&& !is_ladder(lvl, player_x + player_width / 2, player_y + player_height - 1, height, width, cell_size))
		{
			climbing = false;
			onGround = is_floor(lvl, player_x, player_y + player_height + 1, height, width, cell_size)
				|| is_floor(lvl, player_x + player_width / 2, player_y + player_height + 1, height, width, cell_size)
				|| is_floor(lvl, player_x + player_width - 1, player_y + player_height + 1, height, width, cell_size);
		}

		if (onGround && !climbing && !swinging && !ducking && player_y + player_height < height * cell_size - 1)
		{
			char under = lvl[(int)(player_y + player_height + 1) / cell_size][(int)(player_x + player_width / 2) / cell_size];
			if (is_solid_char(under) && under != 'C')
			{
				safe_x = player_x;
				safe_y = player_y;
				safe_screen = current_screen;
			}
		}

		if (player_y + player_height >= height * cell_size - 1)
		{
			health -= reduced_damage(20, shield_timer);
			hurt_timer = 60;
			current_screen = safe_screen;
			enter_screen(lvl, crumble, vine, crumble_screens, vine_screens, level, current_screen, height, width);
			clear_shots(shot_active, max_shots);
			clear_player_projectiles(bullet_active, max_bullets, grenade_active, max_grenades);
			player_x = safe_x;
			player_y = safe_y;
			velocityY = 0;
			onGround = false;
			climbing = false;
			swinging = false;
			ducking = false;
			player_height = stand_height;
		}

		moving = (player_x != old_x) && !climbing && !swinging;
		climb_moving = (climbing && player_y != old_y) || swinging;

		switch_weapon(weapon);
		int old_magnum = magnum_ammo;
		int old_grenade = grenade_ammo;
		fire_weapon(weapon, prev_fire, magnum_ammo, grenade_ammo, whip_timer, bullet_x, bullet_y, bullet_dir, bullet_active, max_bullets, grenade_x, grenade_y, grenade_vx, grenade_vy, grenade_active, max_grenades, player_x, player_y, facingRight, player_width, player_height);
		if (whip_timer > 0)
			whip_timer -= 1;
		if (magnum_ammo < old_magnum || grenade_ammo < old_grenade)
			shoot_timer = 10;
		if (shoot_timer > 0)
			shoot_timer -= 1;

		bool slow_frame = (slow_timer > 0 && anim_counter % 2 == 1);
		if (!slow_frame)
		{
			update_bullets(lvl, bullet_x, bullet_y, bullet_dir, bullet_active, max_bullets, 14, screen_x, height, width, cell_size);
			update_grenades(lvl, grenade_x, grenade_y, grenade_vx, grenade_vy, grenade_active, max_grenades, 0.8, screen_x, height, width, cell_size, current_screen, en_type, en_screen, en_x, en_y, en_health, en_alive, max_enemies, score);
			update_enemies(level, lvl, current_screen, player_x, player_y, player_height, en_type, en_screen, en_x, en_y, en_vx, en_vy, en_dir, en_alive, en_ground, en_timer, seed, max_enemies, 0.8, total_screens, screen_x, temp_lvl, height, width, cell_size);
			enemy_fire(current_screen, player_x, en_type, en_screen, en_x, en_y, en_vx, en_vy, en_alive, en_ground, en_timer, max_enemies, shot_x, shot_y, shot_vx, shot_kind, shot_active, max_shots);
			update_enemy_shots(lvl, shot_x, shot_y, shot_vx, shot_kind, shot_active, max_shots, screen_x, height, width, cell_size);
		}

		int bullet_damage = (boost_timer > 0) ? 20 : 10;
		for (int i = 0; i < max_bullets; i += 1)
		{
			if (bullet_active[i] && bullet_hit_enemies(current_screen, en_type, en_screen, en_x, en_y, en_health, en_alive, max_enemies, bullet_x[i], bullet_y[i], 16, 8, bullet_damage, score))
				bullet_active[i] = false;
		}

		float hand_y = ducking ? (player_y + 12) : (player_y + 40);
		if (whip_timer == 0)
		{
			for (int i = 0; i < max_enemies; i += 1)
				whip_hit[i] = false;
		}
		else if (whip_timer <= 5)
		{
			float whip_x = facingRight ? (player_x + player_width) : (player_x - 64);
			whip_hit_enemies(current_screen, en_type, en_screen, en_x, en_y, en_health, en_alive, whip_hit, max_enemies, whip_x, hand_y, 64, 16, 10, score);
		}

		for (int i = 0; i < max_enemies; i += 1)
		{
			if (was_alive[i] && !en_alive[i] && en_type[i] == 0 && en_y[i] + 32 < height * cell_size - 8)
				add_pickup(pk_kind, pk_screen, pk_x, pk_y, pk_active, pk_timer, max_pickups, (random_number(seed, 2) == 0) ? 2 : 0, en_screen[i], en_x[i] + 8, en_y[i], -1);
			if (was_alive[i] && !en_alive[i] && en_health[i] <= 0)
				defeated += 1;
			was_alive[i] = en_alive[i];
		}

		if (hurt_timer > 0)
		{
			hurt_timer -= 1;
		}
		else
		{
			int who = touching_index(current_screen, en_type, en_screen, en_x, en_y, en_alive, max_enemies, player_x, player_y, player_width, player_height);
			int hit = (who >= 0) ? enemy_damage(en_type[who]) : 0;

			for (int i = 0; i < max_shots; i += 1)
			{
				if (shot_active[i])
				{
					int sw = (shot_kind[i] == 1) ? 16 : 24;
					int sh = (shot_kind[i] == 1) ? 16 : 8;
					if (rects_overlap(player_x, player_y, player_width, player_height, shot_x[i], shot_y[i], sw, sh))
					{
						shot_active[i] = false;
						if (hit < 10)
							hit = 10;
					}
				}
			}

			if (hit > 0)
			{
				health -= reduced_damage(hit, shield_timer);
				hurt_timer = 60;
				if (who >= 0 && en_type[who] == 1)
				{
					float push = (player_x + player_width / 2 < en_x[who] + enemy_width(1) / 2) ? -90 : 90;
					for (int k = 0; k < 9; k += 1)
						player_move_x(lvl, player_x, player_y, push / 9, screen_x, cell_size, height, width, player_height, player_width);
					velocityY = -6;
					climbing = false;
					swinging = false;
				}
			}
		}

		update_pickups(current_screen, player_x, player_y, player_width, player_height, pk_kind, pk_screen, pk_x, pk_y, pk_active, pk_timer, max_pickups, magnum_ammo, grenade_ammo, health, max_health, extra_hp, boost_timer, slow_timer, double_jump_on, shield_timer);

		regen_wait -= 1;
		if (regen_wait <= 0)
		{
			float spot_x = 0;
			float spot_y = 0;
			if (find_standable_spot(lvl, seed, height, width, cell_size, spot_x, spot_y))
				add_pickup(pk_kind, pk_screen, pk_x, pk_y, pk_active, pk_timer, max_pickups, 5, current_screen, spot_x, spot_y, 360);
			regen_wait = 1500;
		}

		if (boost_timer > 0)
			boost_timer -= 1;
		if (slow_timer > 0)
			slow_timer -= 1;
		if (shield_timer > 0)
			shield_timer -= 1;

		time_frames += 1;
		if (time_frames >= 60)
		{
			time_frames = 0;
			if (time_left > 0)
				time_left -= 1;
		}
		if (time_left <= 0)
			health = 0;

		if (health <= 0)
		{
			deaths += 1;
			if (deaths >= 3)
			{
				game_state = 1;
			}
			else
			{
				health = max_health + extra_hp;
				extra_hp = 0;
				respawn = true;
				new_level = true;
			}
		}

		if (game_state == 0 && !respawn && touching_exit(lvl, player_x, player_y, player_width, player_height, height, width, cell_size))
		{
			if (level == 1)
			{
				score += 1000;
				int seconds = level_frames / 60;
				if (seconds < 30)
					score += 1200;
				else if (seconds < 45)
					score += 1000;
				else if (seconds < 60)
					score += 500;
			}
			else if (level == 2)
			{
				score += 1500;
			}
			else
			{
				score += 2000;
				if (deaths == 0)
					score += 5000;
			}

			level += 1;
			if (level > 3)
				game_state = 2;
			else
				new_level = true;
		}
		else if (game_state == 0 && !respawn && check_screen_change(player_x, current_screen, total_screens, screen_x, player_width))
		{
			enter_screen(lvl, crumble, vine, crumble_screens, vine_screens, level, current_screen, height, width);
			clear_shots(shot_active, max_shots);
			clear_player_projectiles(bullet_active, max_bullets, grenade_active, max_grenades);
		}

		window.clear();
		display_level(window, lvl, bgSprite, tileSprite, height, width, cell_size);
		draw_pickups(window, pickupSprite, current_screen, pk_kind, pk_screen, pk_x, pk_y, pk_active, max_pickups);
		draw_enemies(window, enemySprite, current_screen, en_type, en_screen, en_x, en_y, en_dir, en_alive, max_enemies);
		draw_enemy_shots(window, shotSprite, shot_x, shot_y, shot_vx, shot_kind, shot_active, max_shots);

		if (hurt_timer % 12 < 6)
			draw_player(window, playerSheet, player_x, player_y, facingRight, ducking, climbing || swinging, onGround, moving, climb_moving, velocityY, anim_counter, whip_timer, shoot_timer, hurt_timer);

		if (whip_timer > 0)
		{
			int whip_frame = 3;
			if (whip_timer > 8)
				whip_frame = 0;
			else if (whip_timer > 5)
				whip_frame = 1;
			else if (whip_timer > 2)
				whip_frame = 2;

			whipSprite.setTextureRect(IntRect(whip_frame * 40, 0, 40, 30));
			whipSprite.setScale(facingRight ? 3 : -3, 3);
			whipSprite.setPosition(facingRight ? player_x : (player_x + player_width), hand_y - 52);
			window.draw(whipSprite);
		}

		draw_projectiles(window, bulletSprite, grenadeSprite, bullet_x, bullet_y, bullet_active, max_bullets, grenade_x, grenade_y, grenade_active, max_grenades);

		int lives = 3 - deaths;
		if (lives < 0)
			lives = 0;
		draw_hud(window, hud, hudBack, screen_x, screen_y, weapon, magnum_ammo, grenade_ammo, health, max_health, time_left, lives, defeated, score, level);
		window.display();
	}

	lvlMusic.stop();
	for (int i = 0; i < height; i += 1)
	{
		delete[] lvl[i];
		delete[] temp_lvl[i];
		delete[] crumble[i];
		delete[] vine[i];
	}
	delete[] lvl;
	delete[] temp_lvl;
	delete[] crumble;
	delete[] vine;

	return 0;
}
