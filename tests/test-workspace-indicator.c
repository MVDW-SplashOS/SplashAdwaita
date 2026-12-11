/*
 * Copyright (C) 2026 SplashOS
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include <adwaita.h>

/* only the widget's own properties (GtkWidget notifies css-classes too) */
static void
own_notify (GObject    *object,
            GParamSpec *pspec,
            int        *data)
{
  if (pspec->owner_type == ADW_TYPE_WORKSPACE_INDICATOR)
    (*data)++;
}

/* number of dots, and the index of the .active one (-1: none) */
static int
dots (AdwWorkspaceIndicator *indicator,
      int                   *active)
{
  GtkWidget *child;
  int n = 0;

  *active = -1;
  for (child = gtk_widget_get_first_child (GTK_WIDGET (indicator)); child; child = gtk_widget_get_next_sibling (child)) {
    g_assert_cmpstr (gtk_widget_get_css_name (child), ==, "dot");
    if (gtk_widget_has_css_class (child, "active"))
      *active = n;
    n++;
  }

  return n;
}

static void
test_adw_workspace_indicator (void)
{
  AdwWorkspaceIndicator *indicator = g_object_ref_sink (ADW_WORKSPACE_INDICATOR (adw_workspace_indicator_new ()));
  int notified = 0, active;
  guint n;

  g_signal_connect (indicator, "notify", G_CALLBACK (own_notify), &notified);

  g_assert_cmpstr (gtk_widget_get_css_name (GTK_WIDGET (indicator)), ==, "workspace-indicator");
  g_assert_cmpuint (adw_workspace_indicator_get_n_workspaces (indicator), ==, 1);
  g_assert_cmpuint (adw_workspace_indicator_get_current (indicator), ==, 0);
  g_assert_cmpint (dots (indicator, &active), ==, 1);
  g_assert_cmpint (active, ==, 0);

  adw_workspace_indicator_set_n_workspaces (indicator, 4);
  adw_workspace_indicator_set_n_workspaces (indicator, 4);
  adw_workspace_indicator_set_current (indicator, 2);
  g_assert_cmpint (dots (indicator, &active), ==, 4);
  g_assert_cmpint (active, ==, 2);
  g_assert_cmpint (notified, ==, 2);

  /* fewer workspaces: dots go, at least one stays */
  g_object_set (indicator, "n-workspaces", 2, "current", 1, NULL);
  g_assert_cmpint (dots (indicator, &active), ==, 2);
  g_assert_cmpint (active, ==, 1);
  adw_workspace_indicator_set_n_workspaces (indicator, 0);
  g_object_get (indicator, "n-workspaces", &n, NULL);
  g_assert_cmpuint (n, ==, 1);
  g_assert_cmpint (dots (indicator, &active), ==, 1);
  /* current past the end: no dot is active */
  g_assert_cmpint (active, ==, -1);
  g_assert_cmpint (notified, ==, 5);

  g_assert_finalize_object (indicator);
}

int
main (int   argc,
      char *argv[])
{
  gtk_test_init (&argc, &argv, NULL);
  adw_init ();

  g_test_add_func ("/Adwaita/WorkspaceIndicator/dots", test_adw_workspace_indicator);

  return g_test_run ();
}
