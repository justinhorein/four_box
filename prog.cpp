// g++ -std=c++20 -O2 -Wall -Wextra prog.cpp -o prog.exe $(pkg-config --cflags --libs gtk4)

// prog.cpp: In function 'void activate(GtkApplication*, gpointer)':

#include <gtk/gtk.h>
#include <random>
#include <string>

using namespace std;

int random_number() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dis(1, 4);
    return dis(gen);
}

static void update_label(GtkWidget *widget, gpointer user_data) {
    (void)user_data; /* unused */
    int num = random_number();
    string label = to_string(num);
    gtk_button_set_label(GTK_BUTTON(widget), label.c_str());
}

static void activate(GtkApplication *app, gpointer user_data) {
    (void)user_data; /* silence unused-parameter warning */
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Basic GTK Window");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 200);

    /* use a 2x2 homogeneous grid so each quadrant is equal-sized */
    GtkWidget* grid = gtk_grid_new();
    gtk_grid_set_row_homogeneous(GTK_GRID(grid), TRUE);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);
    gtk_widget_set_hexpand(grid, TRUE);
    gtk_widget_set_vexpand(grid, TRUE);
    gtk_window_set_child(GTK_WINDOW(window), grid);

    string label = to_string(random_number());
    GtkWidget* button = gtk_button_new_with_label(label.c_str());
    /* make the button expand to fill its cell (top-left quadrant) */
    gtk_widget_set_hexpand(button, TRUE);
    gtk_widget_set_vexpand(button, TRUE);
    gtk_grid_attach(GTK_GRID(grid), button, 0, 0, 1, 1);

    /* three expanding placeholders to occupy the other quadrants */
    label = to_string(random_number());
    GtkWidget* button_2 = gtk_button_new_with_label(label.c_str());
    gtk_widget_set_hexpand(button_2, TRUE); gtk_widget_set_vexpand(button_2, TRUE);
    gtk_grid_attach(GTK_GRID(grid), button_2, 1, 0, 1, 1);

    label = to_string(random_number());
    GtkWidget* button_3 = gtk_button_new_with_label(label.c_str());
    gtk_widget_set_hexpand(button_3, TRUE); gtk_widget_set_vexpand(button_3, TRUE);
    gtk_grid_attach(GTK_GRID(grid), button_3, 0, 1, 1, 1);

    label = to_string(random_number());
    GtkWidget* button_4 = gtk_button_new_with_label(label.c_str());
    gtk_widget_set_hexpand(button_4, TRUE); gtk_widget_set_vexpand(button_4, TRUE);
    gtk_grid_attach(GTK_GRID(grid), button_4, 1, 1, 1, 1);

    /* generate a new random number each click inside the handler */
    g_signal_connect(button, "clicked", G_CALLBACK(update_label), NULL);
    g_signal_connect(button_2, "clicked", G_CALLBACK(update_label), NULL);
    g_signal_connect(button_3, "clicked", G_CALLBACK(update_label), NULL);
    g_signal_connect(button_4, "clicked", G_CALLBACK(update_label), NULL);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv) {
    GtkApplication *app;
    int status;

    app = gtk_application_new("com.example.GtkApp", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app); 

    return status;
}