#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdlib>
#include <ctime>

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const float FPS = 60.0;

// Game variables
float dino_x = 50;
float dino_y = 500; // Ground level
float dino_width = 50;
float dino_height = 50;

bool is_jumping = false;
float jump_velocity = 0;
const float GRAVITY = 0.5;

float speed_multiplier = 1.0; // Initial speed multiplier
time_t start_time = std::time(nullptr); // Start time for speed increase 

struct Obstacle {
    float x;
    float y;
    float width;
    float height;
};

struct Highscore {
    int score;
    std::string name;
};

std::vector<Obstacle> obstacles;
const float OBSTACLE_SPEED = 5.0;
float obstacle_spawn_timer = 0;

int score = 0;
bool game_over = false;

// Highscores
std::vector<Highscore> highscores;

// Loading highscores from a file
void loadHighscores(const std::string &filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        Highscore hs;
        while (file >> hs.score >> hs.name) {
            highscores.push_back(hs);
        }
        file.close();
    }
}

// Saving highscores to a file
void saveHighscores(const std::string &filename) {
    std::ofstream file(filename);
    if (file.is_open()) {
        for (const auto &hs : highscores) {
            file << hs.score << " " << hs.name << "\n";
        }
        file.close();
    }
}

// Rendering highscores
void renderHighscores(ALLEGRO_FONT *font) {
    int y_offset = 100;
    al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, 50, ALLEGRO_ALIGN_CENTER, "Highscores:");
    for (size_t i = 0; i < std::min(static_cast<size_t>(5), highscores.size()); ++i) {
        al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, y_offset,
                      ALLEGRO_ALIGN_CENTER, "%d. %s - %d", static_cast<int>(i + 1), highscores[i].name.c_str(), highscores[i].score);
        y_offset += 30;
    }
}

// Spawn a new obstacle
void spawnObstacle() {
    Obstacle new_obstacle;
    new_obstacle.x = SCREEN_WIDTH;
    new_obstacle.y = 500; // Ground level adjustment
    new_obstacle.width = 30 + rand() % 50; // Random width between 30 and 80
    new_obstacle.height = 50;
    obstacles.push_back(new_obstacle);
}

// Reset the game state
void resetGame() {
    dino_y = 500;
    is_jumping = false;
    jump_velocity = 0;
    obstacles.clear();
    obstacle_spawn_timer = 0;
    score = 0;
    speed_multiplier = 1.0;
    start_time = std::time(nullptr);
    game_over = false;
}


int main() {
    // Initializing Allegro
    if (!al_init()) {
        std::cerr << "Failed to initialize Allegro!\n";
        return -1;
    }

    // Creating display
    ALLEGRO_DISPLAY *display = al_create_display(SCREEN_WIDTH, SCREEN_HEIGHT);
    if (!display) {
        std::cerr << "Failed to create display!\n";
        return -1;
    }


    // Initializing addons
    al_init_primitives_addon();
    al_install_keyboard();
    al_init_font_addon();
    al_init_ttf_addon();

    // Loading font
    ALLEGRO_FONT *font = al_create_builtin_font();

    // Setting up timer and event queue
    ALLEGRO_TIMER *timer = al_create_timer(1.0 / FPS);
    ALLEGRO_EVENT_QUEUE *event_queue = al_create_event_queue();
    al_register_event_source(event_queue, al_get_display_event_source(display));
    al_register_event_source(event_queue, al_get_timer_event_source(timer));
    al_register_event_source(event_queue, al_get_keyboard_event_source());
    al_start_timer(timer);

    // Seed random number generator
    srand(static_cast<unsigned int>(time(0)));

    // Loading highscores
    const std::string filename = "highscores.txt";
    loadHighscores(filename);

    // Asking for player's name
    std::string player_name = "Player";
    bool inputting_name = true;
    char input_buffer[20] = "";
    int input_length = 0;

    bool running = true;
    bool redraw = true;

    while (running) {
        ALLEGRO_EVENT event;
        al_wait_for_event(event_queue, &event);

        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        } else if (event.type == ALLEGRO_EVENT_TIMER) {
            if (inputting_name) {
                redraw = true;
            } else if (!game_over) {
                // Increase speed every 15 seconds
                time_t current_time = std::time(nullptr);
                if (current_time - start_time >= 15) {
                    speed_multiplier += 0.3; // Increase the speed by 30%
                    start_time = current_time; // Reset the timer
                }

                // Adjusting obstacle speed with multiplier
                const float adjusted_speed = OBSTACLE_SPEED * speed_multiplier;

                // Jumping logic
                if (is_jumping) {
                    dino_y -= jump_velocity;
                    jump_velocity -= GRAVITY;
                    if (dino_y >= 500) {
                        dino_y = 500;
                        is_jumping = false;
                    }
                }

                // Spawning obstacles
                obstacle_spawn_timer += 1.0 / FPS;
                if (obstacle_spawn_timer >= 1.5) { // Spawn obstacle every 1.5 seconds
                    spawnObstacle();
                    obstacle_spawn_timer = 0;
                }

                // Move obstacles
                for (auto &obstacle : obstacles) {
                    obstacle.x -= adjusted_speed;
                }

                // Removing off-screen obstacles
                obstacles.erase(std::remove_if(obstacles.begin(), obstacles.end(),
                                               [](const Obstacle &o) { return o.x + o.width < 0; }),
                                obstacles.end());

                // Check for collision
                for (const auto &obstacle : obstacles) {
                    if (dino_x < obstacle.x + obstacle.width && dino_x + dino_width > obstacle.x &&
                        dino_y + dino_height > obstacle.y) {
                        game_over = true;
                        highscores.push_back({score, player_name});
                        std::sort(highscores.begin(), highscores.end(), [](const Highscore &a, const Highscore &b) {
                            return a.score > b.score;
                        });
                        saveHighscores(filename);
                    }
                }

                // Increment score
                score++;
                redraw = true;
            }
        } else if (event.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (inputting_name) {
                if (event.keyboard.keycode == ALLEGRO_KEY_ENTER) {
                    player_name = input_buffer;
                    if (player_name.empty()) player_name = "Player"; // Default name if input is empty
                    inputting_name = false;
                } else if (event.keyboard.keycode == ALLEGRO_KEY_BACKSPACE && input_length > 0) {
                    input_length--;
                    input_buffer[input_length] = '\0';
                }
            } else {
                if (event.keyboard.keycode == ALLEGRO_KEY_SPACE && !is_jumping && !game_over) {
                    is_jumping = true;
                    jump_velocity = 12;
                } else if (event.keyboard.keycode == ALLEGRO_KEY_R && game_over) {
                    resetGame();
                }
            }
        } else if (event.type == ALLEGRO_EVENT_KEY_CHAR && inputting_name) {
            if (input_length < 19 && event.keyboard.unichar >= 32 && event.keyboard.unichar <= 126) {
                input_buffer[input_length] = event.keyboard.unichar;
                input_length++;
                input_buffer[input_length] = '\0';
            }
        }

        if (redraw && al_is_event_queue_empty(event_queue)) {
            redraw = false;

            // Clear screen
            al_clear_to_color(al_map_rgb(0, 0, 0));

            if (inputting_name) {
                al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 20,
                             ALLEGRO_ALIGN_CENTER, "Enter your name:");
                al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2,
                             ALLEGRO_ALIGN_CENTER, input_buffer);
            } else {
                // Draw ground
                al_draw_filled_rectangle(0, 550, SCREEN_WIDTH, SCREEN_HEIGHT, al_map_rgb(50, 205, 50));

                // Draw dinosaur
                al_draw_filled_rectangle(dino_x, dino_y, dino_x + dino_width, dino_y + dino_height, al_map_rgb(255, 255, 0));
                al_draw_rectangle(dino_x, dino_y, dino_x + dino_width, dino_y + dino_height, al_map_rgb(0, 0, 0), 2);

                // Draw obstacles
                for (const auto &obstacle : obstacles) {
                    al_draw_filled_rectangle(obstacle.x, obstacle.y, obstacle.x + obstacle.width, obstacle.y + obstacle.height,
                                             al_map_rgb(139, 69, 19));
                    al_draw_rectangle(obstacle.x, obstacle.y, obstacle.x + obstacle.width, obstacle.y + obstacle.height, al_map_rgb(0, 0, 0), 2);
                }

                // Display the score
                al_draw_textf(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, 20, ALLEGRO_ALIGN_CENTER, "Score: %d", score);

                // Display the high score
                if (!highscores.empty()) {
                    al_draw_textf(font, al_map_rgb(255, 255, 255), 10, 10, 0, "High Score: %d by %s", highscores[0].score, highscores[0].name.c_str());
                }

                if (game_over) {
                    al_draw_text(font, al_map_rgb(255, 0, 0), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 20, 
                                 ALLEGRO_ALIGN_CENTER, "Game Over!");
                    al_draw_text(font, al_map_rgb(255, 255, 255), SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 20, 
                                 ALLEGRO_ALIGN_CENTER, "Press 'R' to Restart");
                }
            }

            al_flip_display();
        }
    }

    // Clean up
    al_destroy_font(font);
    al_destroy_timer(timer);
    al_destroy_event_queue(event_queue);
    al_destroy_display(display);

    return 0;
}

