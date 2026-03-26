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

static void message(GtkWidget *widget) {
    int num = random_number();
    g_print("%d\n", num);
}

static void activate(GtkApplication *app, gpointer user_data) {
    (void)user_data; /* silence unused-parameter warning */
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Basic GTK Window");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 200);

    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_window_set_child(GTK_WINDOW(window), box);

    GtkWidget* button = gtk_button_new_with_label("Click Me");
    gtk_box_append(GTK_BOX(box), button);

    /* generate a new random number each click inside the handler */
    g_signal_connect(button, "clicked", G_CALLBACK(message), NULL);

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