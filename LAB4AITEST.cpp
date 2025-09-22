#include "library.h"

double const pi = acos(-1.0);
double const g = 32.174;

double height(double const initial_velocity, double const time, double const a) {
    return initial_velocity * time * cos(a) - 0.5 * g * time * time;
}

double horizontal_distance(double const initial_velocity, double const time, double const a) {
    return initial_velocity * time * sin(a);
}

double time(double const initial_velocity, double const a) {
    return 2 * initial_velocity * cos(a) / g;
}

bool display_horizontal(double const initial_velocity, double const a, const int cannon_y, const int size, 
    const int hq_xcoord, const int launch_x, const int launch_y, double const timec = 0.0) {

    set_pen_color(color::red);
    const double current_height = height(initial_velocity, timec, a);

    int landx, landy;
    get_position(landx, landy);

    if (((landx >= (((hq_xcoord + 300) / 2) - 1)) && (landx <= ((hq_xcoord + 300) / 2) + 1)) && (landy >= 800)) {
        print("You HIT the wall! Try again.");
        new_line();
        new_line();
        return false;
    }

    if ((landx >= hq_xcoord && landx <= hq_xcoord + 150) && landy >= 900) {
        print("You HIT the enemy headquarters! You WON!");
        new_line();
        new_line();
        print("Final Horizontal Position: ");
        print(landx);
        print(" feet.");
        new_line();
        print("Total Flight Time: ");
        print(timec);
        print(" seconds.");
        new_line();
        return true;
    }

    if (-current_height + launch_y > cannon_y + size * 50) {
        print("You MISSED the enemy headquarters! Try again.");
        new_line();
        new_line();
        print("Final Horizontal Position: ");
        print(landx);
        print(" feet.");
        new_line();
        print("Total Flight Time: ");
        print(timec);
        print(" seconds.");
        new_line();
        new_line();
        return false;
    }

    const double current_dist = horizontal_distance(initial_velocity, timec, a);
    wait(0.001);
    draw_point(launch_x + current_dist, -current_height + launch_y);
    return display_horizontal(initial_velocity, a, cannon_y, size, hq_xcoord, launch_x, launch_y, timec + 0.01);
}

void draw_part_circle(const int line_number, const double line_length) {
    if (line_number > 0) {
        turn_right_by_degrees(1.0);
        draw_distance(line_length);
        draw_part_circle(line_number - 1, line_length);
    }
}

void draw_circle(const double x, const double y, const double radius) {
    const double circumference = 2 * pi * radius;
    const double side_length = circumference / 360;
    move_to(x, y - radius);
    set_heading_degrees(90);
    draw_part_circle(360, side_length);
}

void cannon(const int x, const int y, const int degrees, const double size, int& launch_x, int& launch_y) {
    set_pen_color(color::black);
    set_pen_width(1);
    draw_circle(x, y, 50 * size);
    move_to(x, y);
    set_heading_degrees(degrees - 5);
    draw_distance(200 * size);
    turn_left_by_degrees(85);
    draw_distance(25 * size);

    get_position(launch_x, launch_y);

    draw_distance(25 * size);
    turn_left_by_degrees(85);
    draw_distance(275 * size);
    turn_left_by_degrees(95);
    draw_distance(97.5 * size);
    turn_left_by_degrees(95);
    draw_distance(25 * size);
    set_pen_color(color::white);
    set_pen_width(2.5);
    draw_distance(100 * size);
    set_pen_color(color::black);
}

void draw_rectangle(const int x, const int y, const int width, const int height) {
    move_to(x, y);
    set_heading_degrees(0);
    start_shape();
    draw_distance(height);
    note_position();
    turn_right_by_degrees(90);
    draw_distance(width);
    note_position();
    turn_right_by_degrees(90);
    draw_distance(height);
    note_position();
    turn_right_by_degrees(90);
    draw_distance(width);
    note_position();
}

int make_hq() {
    const int x = random_in_range(750, 1350);
    draw_rectangle(x, 1000, 150, 100);
    draw_rectangle(x + 20, 950, 45, 25);
    draw_rectangle(x + 85, 950, 45, 25);
    draw_rectangle((x + 300) / 2, 1000, 1, 200);
    return x;
}

void game_attempt(const int tries_left, const int hq_xcoord, const int cannon_x, const int cannon_y, const double size) {
    if (tries_left <= 0) {
        print("You lost. Thanks for playing.");
        return;
    }

    cout << "You have " << tries_left << " tries left.";
    new_line();
    print("Launch angle (degrees): ");
    const double degrees = read_double();
    new_line();

    print("Initial velocity (ft/s): ");
    const double initial_velocity = read_double();
    new_line();

	// Couldn't figure out how to do this without using variables. I tried many different ways.
    int launch_x_coord, launch_y_coord;
    cannon(cannon_x, cannon_y, degrees, size, launch_x_coord, launch_y_coord);

    const bool has_won = display_horizontal(initial_velocity, degrees * (pi / 180.0), cannon_y, size, hq_xcoord, launch_x_coord, launch_y_coord);

    if (!has_won) {
        game_attempt(tries_left - 1, hq_xcoord, cannon_x, cannon_y, size);
    }
}

void cannongame(const int x = 125, const int y = 950, const double size = 1.0) {
    make_window(1500, 1000);
    const int hq_xcoord = make_hq();

    print("Welcome to the Cannon Game!"), new_line();
    print("Your goal is to hit the enemy headquarters.");
    new_line();
    new_line();

    game_attempt(3, hq_xcoord, x, y, size);
}

void main() {
    cannongame();
}