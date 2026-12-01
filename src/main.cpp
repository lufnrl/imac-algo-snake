#include <chrono>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <thread>

#include <terminal_ctrl.hpp>

#include "Board.hpp"
#include "Food.hpp"
#include "Snake.hpp"

namespace
{
    struct BoardSize
    {
        int width;
        int height;
    };

    BoardSize choose_board_size()
    {
        BoardSize choice{15, 15};

        std::cout << "Bienvenue dans le jeu du Snake\n";
        std::cout << "Choisissez la taille du plateau :\n";
        std::cout << "1. Petit (15x15)\n";
        std::cout << "2. Moyen (20x20)\n";
        std::cout << "3. Grand (30x20)\n";

        int option{0};

        while (true)
        {
            std::cout << "Votre choix : ";

            if (!(std::cin >> option))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            if (option == 1)
            {
                return choice;
            }
            if (option == 2)
            {
                return {20, 20};
            }
            if (option == 3)
            {
                return {30, 20};
            }
        }
    }

    bool contains(std::vector<Position> const& positions, Position const& position)
    {
        for (Position const& current : positions)
        {
            if (current == position)
            {
                return true;
            }
        }

        return false;
    }

    void draw(Board const& board, Snake const& snake, Position const& food)
    {
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Score : " << snake.score << "  (Echap pour quitter)\n";

        for (int y{0}; y < board.height; ++y)
        {
            for (int x{0}; x < board.width; ++x)
            {
                Position position{x, y};

                if (board.is_wall(position))
                {
                    std::cout << '#';
                }
                else if (!snake.body.empty() && position == snake.body.front())
                {
                    std::cout << 'O';
                }
                else if (contains(snake.body, position))
                {
                    std::cout << 'o';
                }
                else if (position == food)
                {
                    std::cout << '.';
                }
                else
                {
                    std::cout << ' ';
                }
            }

            std::cout << '\n';
        }

        std::cout.flush();
    }
}

int main()
{
    BoardSize const size{choose_board_size()};

    terminal_ctrl::RawModeGuard raw_mode{};
    terminal_ctrl::save_default_attributes();
    terminal_ctrl::set_cursor_visibility(false);

    Board board{size.width, size.height};
    Snake snake{Position{size.width / 2, size.height / 2}, 3};

    std::random_device seed;
    std::mt19937 random_engine{seed()};

    std::optional<Position> food{spawn_food(board, snake, random_engine)};
    if (!food)
    {
        return 0;
    }

    bool running{true};

    while (running)
    {
        draw(board, snake, *food);

        while (std::optional<terminal_ctrl::KeyCode> key{terminal_ctrl::get_key_non_blocking()})
        {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE)
            {
                running = false;
            }
            else if (*key == terminal_ctrl::KeyCode::KEY_UP || *key == terminal_ctrl::KeyCode::KEY_w)
            {
                snake.change_direction(Direction::Up);
            }
            else if (*key == terminal_ctrl::KeyCode::KEY_DOWN || *key == terminal_ctrl::KeyCode::KEY_s)
            {
                snake.change_direction(Direction::Down);
            }
            else if (*key == terminal_ctrl::KeyCode::KEY_LEFT || *key == terminal_ctrl::KeyCode::KEY_a)
            {
                snake.change_direction(Direction::Left);
            }
            else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT || *key == terminal_ctrl::KeyCode::KEY_d)
            {
                snake.change_direction(Direction::Right);
            }
        }

        if (!running)
        {
            break;
        }

        Position const next_head{snake.get_next_head()};

        if (board.is_wall(next_head))
        {
            running = false;
            break;
        }

        bool const eats_food{next_head == *food};
        snake.move(eats_food);

        if (snake.hits_self())
        {
            running = false;
            break;
        }

        if (eats_food)
        {
            snake.score += 10;
            food = spawn_food(board, snake, random_engine);

            if (!food)
            {
                running = false;
                break;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    std::cout << "Fin de la partie\n";
    std::cout << "Score final : " << snake.score << '\n';

    return 0;
}

