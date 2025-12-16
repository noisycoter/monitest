/*
 *  Screentest - CRT/LCD monitor testing utility.
 *  https://tobix.github.io/screentest/
 *  Copyright (C) 2001 Jan "Yenya" Kasprzak <kas@fi.muni.cz>
 *  Copyright (C) 2006-2017 Tobias Gruetzmacher <tobias-screentest@23.gs>
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License version 2 as
 *  published by the Free Software Foundation.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA
 */

#include <config.h>

#include <gtk/gtk.h>
#include <stdlib.h>

#include "gettext.h"
#include "main.h"
#define _(String) gettext(String)

GtkBuilder *builder;

int main(int argc, char *argv[]) {
  guint err;

  int width = -1;
  int height = -1;

  if (argc >= 3) {
    char *endptr_w, *endptr_h;
    
    long w = strtol(argv[1], &endptr_w, 10);
    long h = strtol(argv[2], &endptr_h, 10);

    // Проверка, что конвертация прошла успешно и значения положительны
    if (*endptr_w == '\0' && w > 0 && *endptr_h == '\0' && h > 0) {
      width = (int)w;
      height = (int)h;
      // Сдвигаем аргументы, чтобы GTK их не обрабатывал как свои
      argv[1] = argv[0]; // Перемещаем имя программы на место первого аргумента
      argv += 1;         // Сдвигаем указатель argv
      argc -= 2;         // Уменьшаем счетчик аргументов
    } else {
      fprintf(stderr, "Предупреждение: Неверный формат разрешения. Используйте: %s <ширина> <высота>\n", argv[0]);
    }
  }

  bindtextdomain(PACKAGE, LOCALEDIR);
  bind_textdomain_codeset(PACKAGE, "UTF-8");
  textdomain(PACKAGE);

  gtk_init(&argc, &argv);

  builder = gtk_builder_new();
  err = gtk_builder_add_from_file(builder, DATADIR "/screentest/screentest.ui",
                                  NULL);
  if (err == 0)
    err = gtk_builder_add_from_file(builder, "screentest.ui", NULL);
  if (err == 0) {
    GtkWidget *dialog = gtk_message_dialog_new(
        NULL, GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        GTK_MESSAGE_ERROR, GTK_BUTTONS_CLOSE,
        _("The interface definition file was not found.\n"
          "Please make sure this program is installed correctly."));
    gtk_window_set_title(GTK_WINDOW(dialog), PACKAGE_NAME);
    gtk_dialog_run(GTK_DIALOG(dialog));
    exit(1);
  }

  gtk_builder_connect_signals(builder, NULL);

  GtkWidget *mainwin = GTK_WIDGET(gtk_builder_get_object(builder, "mainwin"));
  GtkWindow *window = GTK_WINDOW(mainwin);

  if (width > 0 && height > 0) {
    gtk_window_set_default_size(window, width, height);
    
    gtk_window_set_resizable(window, FALSE);

    //gtk_window_resize(GTK_WINDOW(mainwin), width, height);
  }


  gtk_widget_show_all(mainwin);
  gtk_main();
  return 0;
}

