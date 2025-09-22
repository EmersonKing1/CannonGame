#include "library.h"

double const pi = acos(-1.0);
double const g = 32.174;

int launchxcoord;
int launchycoord;
int floorlevel;
int xcoord;
int landx;
int landy;

double height(double const initial_velocity, double const time, double const a) {
    return initial_velocity * time * cos(a) - 0.5 * g * time * time;
}

double horizontal_distance(double const initial_velocity, double const time, double const a) {
    return initial_velocity * time * sin(a);
}

double time(double const initial_velocity, double const a) {
    return 2 * initial_velocity * cos(a) / g;
}

void test_height(double const initial_velocity, double const a, double const timec = 0) {
    if (timec > time(initial_velocity, a)) {
        print("After ");
        print(time(initial_velocity, a));
        print(" seconds, height is ");
        print(height(initial_velocity, time(initial_velocity, a), a));
        print(" feet.");
        new_line();
        return;
    }

    print("After ");
    print(timec);
    print(" seconds, height is ");
    print(height(initial_velocity, timec, a));
    print(" feet.");
    new_line();
    test_height(initial_velocity, a, timec + 0.3);
}

void interactive_test() {
    print("Initial velocity: ");
    double v = read_double();
    new_line();

    print("Launch angle (radians): ");
    double a = read_double();
    new_line();

    print("Total flight time = ");
    print(time(v, a));
    print(" seconds.");
    new_line();
    test_height(v, 0, a);
}

void display_heights(double const initial_velocity, double const a, double const timec = 0.0) {
    if (timec > time(initial_velocity, a)) {
        return;
    }
    draw_point(250.0, height(initial_velocity, timec, a));
    display_heights(initial_velocity, timec + 0.1, a);
}

bool display_horizontal(double const initial_velocity, double const a, const int y, const int size, double const timec = 0.0) {
    set_pen_color(color::red);
    double const current_height = height(initial_velocity, timec, a);

    if (((landx >= (((xcoord + 300) / 2) - 1)) && (landx <= ((xcoord + 300) / 2) + 1)) && (landy >= 800)) {
        print("You HIT the wall! Try again.");
        new_line();
        new_line();
        return false;
    }

    if ((landx >= xcoord && landx <= xcoord + 150) && landy >= 900) {
        print("You HIT the enemy headquarters! You WON!");
        new_line();
        new_line();

        double const final_dist = horizontal_distance(initial_velocity, timec, a);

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

    if (-current_height + launchycoord > y + size * 50) {
        double const final_dist = horizontal_distance(initial_velocity, timec, a);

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

    double const current_dist = horizontal_distance(initial_velocity, timec, a);
    wait(0.001);
    draw_point(launchxcoord + current_dist, -current_height + launchycoord);
    get_position(landx, landy);
    display_horizontal(initial_velocity, a, y, size, timec + 0.01);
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

void cannon(const int x, const int y, const int degrees, const double size) {
    set_pen_color(color::black);
    set_pen_width(1);
    draw_circle(x, y, 50 * size);
    move_to(x, y);
    set_heading_degrees(degrees - 5);
    draw_distance(200 * size);
    turn_left_by_degrees(85);
    draw_distance(25 * size);
    get_position(launchxcoord, launchycoord);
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

void make_hq() {
    xcoord = random_in_range(750, 1350);
    draw_rectangle(xcoord, 1000, 150, 100);
    draw_rectangle(xcoord + 20, 950, 45, 25);
    draw_rectangle(xcoord + 85, 950, 45, 25);
    draw_rectangle((xcoord + 300) / 2, 1000, 1, 200);
}

void cannongame(const int x = 125, const int y = 950, const double size = 1.0) {
    make_window(1500, 1000);
    make_hq();
    print("Welcome to the Cannon Game!"), new_line();
    print("Your goal is to hit the enemy headquarters.");
    new_line();
    new_line();

    for (int i = 0; i < 3; i++) {
        cout << "You have " << 3 - i << " tries left." << endl;
        print("Launch angle (degrees): ");
        double degrees = read_double();
        new_line();

        cannon(x, y, degrees, size);

        print("Initial velocity (ft/s): ");
        double initial_velocity = read_double();
        new_line();

        landx = 0;
        landy = 0;
        if (display_horizontal(initial_velocity, degrees * (pi / 180.0), y, size)) {
            return;
        }
    }
    print("You lost. Thanks for playing.");
}

void main() {
    cannongame();
}