#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <optional>

using namespace std;

// Maze size and size of box in pixels
const int total_rows = 15;
const int total_cols = 21;
const float box_size = 42.0f;

// Speed
float player_speed_px = 200.0f;
float dragon_speed_px = 155.0f;

// To keep maze at center of screen
const float start_x = 242.0f;
const float start_y = 91.0f;

// 2D Array Map: 0 = Path, 1 = Wall, 2 = Player, 3 = Dragon, 4 = Key, 5 = Exit
int maze[total_rows][total_cols] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 4, 1},
    {1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 4, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 5},
    {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1},
    {1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0, 1, 1},
    {1, 4, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

//  Grid position of Player and Dragon (row, col)
int player_row = 1, player_col = 1;
bool player_right = true;
int player_frame = 0;

int dragon_row = 13, dragon_col = 18;
bool dragon_right = true;
int dragon_frame = 0;

// Game score aur timers
int keys_collected = 0;
float time_left = 100.0f;
float player_timer = 0.0f;
float dragon_timer = 0.0f;
float anim_timer = 0.0f;

// Image load and removal of black background
bool load_sprite(string file_name, sf::Texture& tex, int& frame_w, int& frame_h) {
    sf::Image img;
    if (!img.loadFromFile(file_name)) return false;

    for (unsigned int y = 0; y < img.getSize().y; y++) 
    { 
        //JPG format does not support transparency. That's why we remove any colour < 18,(It means black or very dark colour)
        for (unsigned int x = 0; x < img.getSize().x; x++) 
        {
            sf::Color c = img.getPixel({x, y});
            if (c.r < 18 && c.g < 18 && c.b < 18) 
            {
                img.setPixel({x, y}, sf::Color::Transparent);
            }
        }
    }
    if (tex.loadFromImage(img)) 
    {
        frame_w = img.getSize().x / 4;
        frame_h = img.getSize().y;
        return true;
    }
    return false;
}

// Shortest Path Algorithm (BFS)
void move_dragon() 
{
    int steps[total_rows][total_cols];
    for (int r = 0; r < total_rows; r++) 
    {
        for (int c = 0; c < total_cols; c++) 
        {
            steps[r][c] = 9999;
        }
    }

    int q_row[total_rows * total_cols], q_col[total_rows * total_cols];
    int front = 0, back = 0;

    // Player movement starts at 0
    steps[player_row][player_col] = 0;
    q_row[back] = player_row;
    q_col[back] = player_col;
    back++;

    int move_r[4] = {-1, 1, 0, 0}; // Upar, Neeche, Left, Right
    int move_c[4] = {0, 0, -1, 1};

    while (front < back) 
    {
        int r = q_row[front];
        int c = q_col[front];
        front++;

        for (int i = 0; i < 4; i++) 
        {
            int nr = r + move_r[i];
            int nc = c + move_c[i];

            if (nr >= 0 && nr < total_rows && nc >= 0 && nc < total_cols) 
            {
                // Only 1(Wall) is obstacle
                if (maze[nr][nc] != 1 && steps[nr][nc] == 9999) 
                {
                    steps[nr][nc] = steps[r][c] + 1;
                    q_row[back] = nr;
                    q_col[back] = nc;
                    back++;
                }
            }
        }
    }

    // choose less steps path on surrounding of 4 blocks of dragon
    int best_r = dragon_row, best_c = dragon_col;
    int min_steps = 9999;

    for (int i = 0; i < 4; i++) 
    {
        int nr = dragon_row + move_r[i];
        int nc = dragon_col + move_c[i];

       if (nr >= 0 && nr < total_rows && nc >= 0 && nc < total_cols) 
       {
            if (maze[nr][nc] != 1 && maze[nr][nc] != 5 && steps[nr][nc] < min_steps) 
            {
                min_steps = steps[nr][nc];
                best_r = nr;
                best_c = nc;
            }
        }
    }

    if (best_c > dragon_col) dragon_right = true;
    else if (best_c < dragon_col) dragon_right = false;

    dragon_row = best_r;
    dragon_col = best_c;
}

int main() {
    sf::RenderWindow window(sf::VideoMode({1366, 768}), "Dragon Escape Maze");
    window.setFramerateLimit(60);

    sf::Font font;
    bool has_font = font.openFromFile("arial.ttf");

    sf::Texture player_tex, dragon_tex;
    int pw = 0, ph = 0, dw = 0, dh = 0; //player_width, height, dragon_width and height
    bool has_player = load_sprite("player.png", player_tex, pw, ph);
    bool has_dragon = load_sprite("dragon.jpg", dragon_tex, dw, dh);
    sf::Sprite player_sprite(player_tex), dragon_sprite(dragon_tex);

    sf::RectangleShape player_box({32, 32}), dragon_box({32, 64}); // If image cannot then this is an alternative
    player_box.setFillColor(sf::Color::Cyan);
    dragon_box.setFillColor(sf::Color::Red);

    sf::RectangleShape floor_tile({40, 40}), wall_tile({42, 42}), door_tile({38, 38});
    floor_tile.setFillColor(sf::Color(42, 48, 56));
    wall_tile.setFillColor(sf::Color(150, 156, 165));
    wall_tile.setOutlineThickness(2);
    wall_tile.setOutlineColor(sf::Color(60, 65, 75));

    sf::CircleShape key_circle(11);
    key_circle.setFillColor(sf::Color(255, 215, 0)); //R:255 , G: 215 , B: 0 which makes a Golden colour

    sf::Text info_text(font, "", 24);
    info_text.setPosition({420, 28});

    // Find Player (2) and Dragon (3) starting location in 2D array 
    for (int r = 0; r < total_rows; r++) {
        for (int c = 0; c < total_cols; c++) {
            if (maze[r][c] == 2) { player_row = r; player_col = c; maze[r][c] = 0; }
            if (maze[r][c] == 3) { dragon_row = r; dragon_col = c; maze[r][c] = 0; }
        }
    }

    sf::Clock clock;

    while (window.isOpen()) {
        float delta_time = clock.restart().asSeconds();

        while (const optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
        }

        //  Player Movement
        player_timer += delta_time;
        if (player_timer >= (box_size / player_speed_px)) {
            int next_r = player_row;
            int next_c = player_col;
// W =next_row--( because W will lead us to Row 3 to Row 2 and Row 1)
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) next_r--;
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) next_r++;
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) { next_c--; player_right = false; }
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) { next_c++; player_right = true; }

            if ((next_r != player_row || next_c != player_col) && maze[next_r][next_c] != 1) {
                player_row = next_r;
                player_col = next_c;
                player_timer = 0.0f;
            }
        }

        // Dragon Shortest Path Movement
        dragon_timer += delta_time;
        if (dragon_timer >= (box_size / dragon_speed_px)) {
            move_dragon();
            dragon_timer = 0.0f; // It will reset dragon timer otherwise dragon will catch withing seconds
        }

        //  Changing of Animation frames
        anim_timer += delta_time;
        if (anim_timer >= 0.15f) {
            player_frame = (player_frame + 1) % 4;
            dragon_frame = (dragon_frame + 1) % 4;
            anim_timer = 0.0f;
        }

        //  Key pick up, Timer aur and Win/Lost check 
        if (maze[player_row][player_col] == 4) {
            maze[player_row][player_col] = 0;
            keys_collected++;
        }
        if (maze[player_row][player_col] == 5 && keys_collected == 3) {
            cout << "Win" << endl;
            window.close();
        }
        if (dragon_row == player_row && dragon_col == player_col) {
            cout << "Lost" << endl;
            window.close();
        }

        time_left -= delta_time;
        if (time_left <= 0.0f) {
            cout << "Lost" << endl;
            window.close();
        }

        // Drawing everything on screen
        window.clear(sf::Color(18, 20, 24));

        for (int r = 0; r < total_rows; r++) {
            for (int c = 0; c < total_cols; c++) 
            {
                float x = start_x + c * box_size;
                float y = start_y + r * box_size;
                floor_tile.setPosition({x + 1, y + 1});
                window.draw(floor_tile);

                if (maze[r][c] == 1) 
                { 
                    wall_tile.setPosition({x, y}); window.draw(wall_tile);
                }
                else if (maze[r][c] == 4) 
                { 
                    key_circle.setPosition({x + 10, y + 10}); window.draw(key_circle); 
                }
                else if (maze[r][c] == 5) 
                {
                    door_tile.setPosition({x + 2, y + 2});
                    if (keys_collected == 3) 
                    {
                        door_tile.setFillColor(sf::Color(0, 220, 80));
                    } else 
                    {
                        door_tile.setFillColor(sf::Color(160, 30, 30));
                    }
                    window.draw(door_tile);
                }
            }
        }
     // Rendering section
        float px = start_x + player_col * box_size + 5;
        float py = start_y + player_row * box_size + 5;
        if (has_player) 
        {
            player_sprite.setTextureRect(sf::IntRect({player_frame * pw, 0}, {pw, ph}));
            float sx = 32.0f / pw, sy = 32.0f / ph;
            player_sprite.setScale({player_right ? sx : -sx, sy});
            player_sprite.setPosition({player_right ? px : px + 32, py});
            window.draw(player_sprite);
        } 
        else 
        { 
            player_box.setPosition({px, py}); window.draw(player_box);
        }

        float dx = start_x + dragon_col * box_size + 5;
        float dy = start_y + dragon_row * box_size - 22;
        if (has_dragon) 
        {
            dragon_sprite.setTextureRect(sf::IntRect({dragon_frame * dw, 0}, {dw, dh}));
            float sx = 32.0f / dw, sy = 64.0f / dh;
            dragon_sprite.setScale({dragon_right ? sx : -sx, sy});
            dragon_sprite.setPosition({dragon_right ? dx : dx + 32, dy});
            window.draw(dragon_sprite);
        } 
        else 
        { 
            dragon_box.setPosition({dx, dy}); window.draw(dragon_box); 
        }

        if (has_font) 
        {
            info_text.setString("Keys: " + to_string(keys_collected) + "/3   |   Exit: " + (keys_collected == 3 ? "OPEN" : "LOCKED") + "   |   Time: " + to_string((int)time_left) + "s");
            window.draw(info_text);
        }

        window.display();
    }
    return 0;
}