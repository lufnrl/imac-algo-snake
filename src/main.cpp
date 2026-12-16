#include <algorithm>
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

    void draw(Board const& board, Snake const& snake, Position const& food, std::optional<Position> const& freeze, int freeze_frames, std::optional<Position> const& ghost, int ghost_frames, std::optional<Position> const& slow, int slow_frames)
    {
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Score : " << snake.score;
        if (freeze_frames > 0)
        {
            std::cout << "  Gele actif : " << freeze_frames;
        }
        if (ghost_frames > 0)
        {
            std::cout << "  Fantome actif : " << ghost_frames;
        }
        if (slow_frames > 0)
        {
            std::cout << "  Ralentisseur actif : " << slow_frames;
        }
        std::cout << "  (Echap pour quitter)\n";

        std::cout << "* : Gele | @ : Fantome | ~ : Ralentisseur\n";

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
                else if (freeze && position == *freeze)
                {
                    std::cout << '*';
                }
                else if (ghost && position == *ghost)
                {
                    std::cout << '@';
                }
                else if (slow && position == *slow)
                {
                    std::cout << '~';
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

    std::optional<Position> spawn_freeze(Board const& board, Snake const& snake, Position const& food, std::mt19937& random_engine)
    {
        std::vector<Position> empty_positions;

        for (int y{1}; y < board.height - 1; ++y)
        {
            for (int x{1}; x < board.width - 1; ++x)
            {
                Position position{x, y};

                if (board.is_wall(position) || position == food || contains(snake.body, position))
                {
                    continue;
                }

                empty_positions.push_back(position);
            }
        }

        if (empty_positions.empty())
        {
            return std::nullopt;
        }

        std::shuffle(empty_positions.begin(), empty_positions.end(), random_engine);
        return empty_positions.front();
    }

    std::optional<Position> spawn_ghost(Board const& board, Snake const& snake, Position const& food, std::mt19937& random_engine)
    {
        std::vector<Position> empty_positions;

        for (int y{1}; y < board.height - 1; ++y)
        {
            for (int x{1}; x < board.width - 1; ++x)
            {
                Position position{x, y};

                if (board.is_wall(position) || position == food || contains(snake.body, position))
                {
                    continue;
                }

                empty_positions.push_back(position);
            }
        }

        if (empty_positions.empty())
        {
            return std::nullopt;
        }

        std::shuffle(empty_positions.begin(), empty_positions.end(), random_engine);
        return empty_positions.front();
    }

    std::optional<Position> spawn_slowdown(Board const& board, Snake const& snake, Position const& food, std::optional<Position> const& freeze, std::optional<Position> const& ghost, std::mt19937& random_engine)
    {
        std::vector<Position> empty_positions;

        for (int y{1}; y < board.height - 1; ++y)
        {
            for (int x{1}; x < board.width - 1; ++x)
            {
                Position position{x, y};

                if (board.is_wall(position) || position == food || contains(snake.body, position)
                    || (freeze && position == *freeze) || (ghost && position == *ghost))
                {
                    continue;
                }

                empty_positions.push_back(position);
            }
        }

        if (empty_positions.empty())
        {
            return std::nullopt;
        }

        std::shuffle(empty_positions.begin(), empty_positions.end(), random_engine);
        return empty_positions.front();
    }

    Position wrap_through_wall(Board const& board, Position position)
    {
        if (position.x == 0)
        {
            position.x = board.width - 2;
        }
        else if (position.x == board.width - 1)
        {
            position.x = 1;
        }

        if (position.y == 0)
        {
            position.y = board.height - 2;
        }
        else if (position.y == board.height - 1)
        {
            position.y = 1;
        }

        return position;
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

    std::optional<Position> freeze;
    int freeze_frames{0};
    int frame_counter{0};

    std::optional<Position> ghost;
    int ghost_frames{0};

    std::optional<Position> slow;
    int slow_frames{0};

    bool running{true};

    while (running)
    {
        draw(board, snake, *food, freeze, freeze_frames, ghost, ghost_frames, slow, slow_frames);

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

        ++frame_counter;

        if (!freeze && frame_counter % 50 == 0)
        {
            std::uniform_int_distribution<int> chance{0, 99};
            if (chance(random_engine) < 20)
            {
                freeze = spawn_freeze(board, snake, *food, random_engine);
            }
        }

        if (!ghost && frame_counter % 50 == 0)
        {
            std::uniform_int_distribution<int> chance{0, 99};
            if (chance(random_engine) < 20)
            {
                ghost = spawn_ghost(board, snake, *food, random_engine);
            }
        }

        if (!slow && frame_counter % 50 == 0)
        {
            std::uniform_int_distribution<int> chance{0, 99};
            if (chance(random_engine) < 20)
            {
                slow = spawn_slowdown(board, snake, *food, freeze, ghost, random_engine);
            }
        }

        Position next_head{snake.get_next_head()};

        if (board.is_wall(next_head) && ghost_frames == 0)
        {
            running = false;
            break;
        }

        if (ghost_frames > 0 && board.is_wall(next_head))
        {
            next_head = wrap_through_wall(board, next_head);
        }

        bool const eats_food{next_head == *food};
        bool const eats_freeze{freeze && next_head == *freeze};
        bool const touches_ghost{ghost && next_head == *ghost};
        bool const touches_slow{slow && next_head == *slow};

        if (eats_freeze)
        {
            freeze_frames = 50;
            freeze.reset();
        }

        if (touches_ghost)
        {
            ghost_frames = 50;
            ghost.reset();
        }

        if (touches_slow)
        {
            slow_frames = 50;
            slow.reset();
        }

        snake.move_to(next_head, eats_food && freeze_frames == 0);

        if (snake.hits_self() && ghost_frames == 0)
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

        if (freeze_frames > 0)
        {
            --freeze_frames;
        }

        if (ghost_frames > 0)
        {
            --ghost_frames;
        }

        if (slow_frames > 0)
        {
            --slow_frames;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(slow_frames > 0 ? 300 : 150));
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    std::cout << "Fin de la partie\n";
    std::cout << "Score final : " << snake.score << '\n';

    return 0;
}

