/*
 * Copyright (C) 2026 SplashOS
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include <adwaita.h>

static void
increment (int *data)
{
  (*data)++;
}

/* only the widget's own properties (GtkWidget notifies css-classes too) */
static void
own_notify (GObject    *object,
            GParamSpec *pspec,
            int        *data)
{
  if (pspec->owner_type == ADW_TYPE_FEATURE_TOGGLE)
    (*data)++;
}

static GtkWidget *
find_button (AdwFeatureToggle *toggle,
             const char       *css_class)
{
  GtkWidget *box = gtk_widget_get_first_child (GTK_WIDGET (toggle));
  GtkWidget *child;

  for (child = gtk_widget_get_first_child (box); child; child = gtk_widget_get_next_sibling (child))
    if (gtk_widget_has_css_class (child, css_class))
      return child;

  return NULL;
}

static void
test_adw_feature_toggle_properties (void)
{
  AdwFeatureToggle *toggle = g_object_ref_sink (ADW_FEATURE_TOGGLE (adw_feature_toggle_new ()));
  int notified = 0;
  char *s = NULL;

  g_signal_connect (toggle, "notify", G_CALLBACK (own_notify), &notified);

  g_assert_cmpstr (adw_feature_toggle_get_title (toggle), ==, "");
  g_assert_cmpstr (adw_feature_toggle_get_subtitle (toggle), ==, "");
  g_assert_null (adw_feature_toggle_get_icon_name (toggle));
  g_assert_false (adw_feature_toggle_get_active (toggle));
  g_assert_false (adw_feature_toggle_get_has_menu (toggle));

  adw_feature_toggle_set_title (toggle, "Wi-Fi");
  adw_feature_toggle_set_title (toggle, "Wi-Fi");
  g_assert_cmpstr (adw_feature_toggle_get_title (toggle), ==, "Wi-Fi");
  g_assert_cmpint (notified, ==, 1);

  g_object_set (toggle, "subtitle", "HomeNet", "icon-name", "network-wireless-symbolic", NULL);
  g_object_get (toggle, "subtitle", &s, NULL);
  g_assert_cmpstr (s, ==, "HomeNet");
  g_free (s);
  g_assert_cmpstr (adw_feature_toggle_get_icon_name (toggle), ==, "network-wireless-symbolic");
  g_assert_cmpint (notified, ==, 3);

  adw_feature_toggle_set_active (toggle, TRUE);
  adw_feature_toggle_set_active (toggle, 2);
  g_assert_true (adw_feature_toggle_get_active (toggle));
  g_assert_true (gtk_widget_has_css_class (GTK_WIDGET (toggle), "active"));
  g_assert_cmpint (notified, ==, 4);

  g_object_set (toggle, "has-menu", TRUE, NULL);
  g_assert_true (adw_feature_toggle_get_has_menu (toggle));
  g_assert_true (gtk_widget_has_css_class (GTK_WIDGET (toggle), "has-menu"));
  g_assert_true (gtk_widget_get_visible (find_button (toggle, "menu")));
  g_assert_cmpint (notified, ==, 5);

  adw_feature_toggle_set_subtitle (toggle, NULL);
  adw_feature_toggle_set_has_menu (toggle, FALSE);
  adw_feature_toggle_set_active (toggle, FALSE);
  g_assert_false (gtk_widget_has_css_class (GTK_WIDGET (toggle), "active"));
  g_assert_false (gtk_widget_has_css_class (GTK_WIDGET (toggle), "has-menu"));
  g_assert_cmpint (notified, ==, 8);

  g_assert_finalize_object (toggle);
}

static void
test_adw_feature_toggle_signals (void)
{
  AdwFeatureToggle *toggle = g_object_ref_sink (ADW_FEATURE_TOGGLE (adw_feature_toggle_new ()));
  int toggled = 0, menu = 0;

  g_signal_connect_swapped (toggle, "toggled", G_CALLBACK (increment), &toggled);
  g_signal_connect_swapped (toggle, "menu-activated", G_CALLBACK (increment), &menu);

  /* set from code: no "toggled" */
  adw_feature_toggle_set_active (toggle, TRUE);
  g_assert_cmpint (toggled, ==, 0);

  /* a click flips it and reports it */
  g_signal_emit_by_name (find_button (toggle, "main"), "clicked");
  g_assert_false (adw_feature_toggle_get_active (toggle));
  g_assert_cmpint (toggled, ==, 1);

  adw_feature_toggle_set_has_menu (toggle, TRUE);
  g_signal_emit_by_name (find_button (toggle, "menu"), "clicked");
  g_assert_cmpint (menu, ==, 1);
  g_assert_cmpint (toggled, ==, 1);

  g_assert_finalize_object (toggle);
}

int
main (int   argc,
      char *argv[])
{
  gtk_test_init (&argc, &argv, NULL);
  adw_init ();

  g_test_add_func ("/Adwaita/FeatureToggle/properties", test_adw_feature_toggle_properties);
  g_test_add_func ("/Adwaita/FeatureToggle/signals", test_adw_feature_toggle_signals);

  return g_test_run ();
}
