// g++ -std=c++20 -O2 -Wall -Wextra prog.cpp -o prog.exe -w $(pkg-config --cflags --libs gtk4)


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
    /* only respond if the clicked widget is currently the green one */
    GtkStyleContext *clicked_ctx = gtk_widget_get_style_context(widget);
    if (!gtk_style_context_has_class(clicked_ctx, "green"))
        return;

    /* user_data is the window so we can find all buttons */
    GtkWidget *window = GTK_WIDGET(user_data);

    /* find the currently green button index */
    int current = 0;
    for (int i = 1; i <= 4; ++i) {
        std::string key = "btn" + std::to_string(i);
        GtkWidget *b = GTK_WIDGET(g_object_get_data(G_OBJECT(window), key.c_str()));
        if (!b) continue;
        GtkStyleContext *ctx = gtk_widget_get_style_context(b);
        if (gtk_style_context_has_class(ctx, "green")) {
            current = i;
            break;
        }
    }

    /* pick a new random number different from the current one */
    int num;
    do { num = random_number(); } while (num == current);

    for (int i = 1; i <= 4; ++i) {
        std::string key = "btn" + std::to_string(i);
        GtkWidget *b = GTK_WIDGET(g_object_get_data(G_OBJECT(window), key.c_str()));
        if (!b) continue;
        GtkStyleContext *ctx = gtk_widget_get_style_context(b);
        if (i == num) {
            gtk_style_context_add_class(ctx, "green");
            gtk_widget_set_sensitive(b, TRUE);
        } else {
            gtk_style_context_remove_class(ctx, "green");
            gtk_widget_set_sensitive(b, FALSE);
        }
    }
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

    /* install a simple CSS class to highlight a green button */
    GtkCssProvider *provider = gtk_css_provider_new();
    /* target the GtkButton node so the button background is painted */
    gtk_css_provider_load_from_data(provider,
        "button.green { background-color:rgb(109, 215, 114); color: white; background-image: none; }",
        -1);
    GdkDisplay *display = gdk_display_get_default();
    gtk_style_context_add_provider_for_display(display, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);

    /* label buttons 1..4 */
    GtkWidget* button = gtk_button_new_with_label("1");
    /* make the button expand to fill its cell (top-left quadrant) */
    gtk_widget_set_hexpand(button, TRUE);
    gtk_widget_set_vexpand(button, TRUE);
    gtk_grid_attach(GTK_GRID(grid), button, 0, 0, 1, 1);

    GtkWidget* button_2 = gtk_button_new_with_label("2");
    gtk_widget_set_hexpand(button_2, TRUE); gtk_widget_set_vexpand(button_2, TRUE);
    gtk_grid_attach(GTK_GRID(grid), button_2, 1, 0, 1, 1);

    GtkWidget* button_3 = gtk_button_new_with_label("3");
    gtk_widget_set_hexpand(button_3, TRUE); gtk_widget_set_vexpand(button_3, TRUE);
    gtk_grid_attach(GTK_GRID(grid), button_3, 0, 1, 1, 1);

    GtkWidget* button_4 = gtk_button_new_with_label("4");
    gtk_widget_set_hexpand(button_4, TRUE); gtk_widget_set_vexpand(button_4, TRUE);
    gtk_grid_attach(GTK_GRID(grid), button_4, 1, 1, 1, 1);

    /* store buttons on the window so the handler can find them */
    g_object_set_data(G_OBJECT(window), "btn1", button);
    g_object_set_data(G_OBJECT(window), "btn2", button_2);
    g_object_set_data(G_OBJECT(window), "btn3", button_3);
    g_object_set_data(G_OBJECT(window), "btn4", button_4);

    /* make only button 1 green and sensitive at start */
    GtkStyleContext *ctx1 = gtk_widget_get_style_context(button);
    gtk_style_context_add_class(ctx1, "green");
    gtk_widget_set_sensitive(button, TRUE);
    gtk_widget_set_sensitive(button_2, FALSE);
    gtk_widget_set_sensitive(button_3, FALSE);
    gtk_widget_set_sensitive(button_4, FALSE);

    g_signal_connect(button, "clicked", G_CALLBACK(update_label), window);
    g_signal_connect(button_2, "clicked", G_CALLBACK(update_label), window);
    g_signal_connect(button_3, "clicked", G_CALLBACK(update_label), window);
    g_signal_connect(button_4, "clicked", G_CALLBACK(update_label), window);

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