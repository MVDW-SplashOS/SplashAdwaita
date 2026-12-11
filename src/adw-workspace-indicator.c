/*
 * Copyright (C) 2026 SplashOS
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include "config.h"

#include "adw-workspace-indicator.h"

#include "adw-gizmo-private.h"

/**
 * AdwWorkspaceIndicator:
 *
 * The workspaces as dots, the current one as a wider pill (GNOME's
 * Activities button). Width and color changes animate through CSS
 * transitions.
 *
 * ## CSS nodes
 *
 * ```
 * workspace-indicator
 * ├── dot
 * ├── dot.active
 * ╰── dot
 * ```
 *
 * Since: 1.6 (SplashOS)
 */

struct _AdwWorkspaceIndicator
{
  GtkWidget parent_instance;

  guint n_workspaces;
  guint current;
};

G_DEFINE_FINAL_TYPE (AdwWorkspaceIndicator, adw_workspace_indicator, GTK_TYPE_WIDGET)

enum {
  PROP_0,
  PROP_N_WORKSPACES,
  PROP_CURRENT,
  LAST_PROP,
};

static GParamSpec *props[LAST_PROP];

/* Make the dots match n_workspaces / current, reusing the existing ones so
 * CSS transitions run (a new dot would just appear in its final state). */
static void
sync_dots (AdwWorkspaceIndicator *self)
{
  GtkWidget *child = gtk_widget_get_first_child (GTK_WIDGET (self));
  guint i;

  for (i = 0; i < self->n_workspaces; i++) {
    if (!child) {
      child = adw_gizmo_new ("dot", NULL, NULL, NULL, NULL, NULL, NULL);
      gtk_widget_set_valign (child, GTK_ALIGN_CENTER);
      gtk_widget_set_can_target (child, FALSE);
      gtk_widget_set_parent (child, GTK_WIDGET (self));
    }

    if (i == self->current)
      gtk_widget_add_css_class (child, "active");
    else
      gtk_widget_remove_css_class (child, "active");

    child = gtk_widget_get_next_sibling (child);
  }

  while (child) {
    GtkWidget *next = gtk_widget_get_next_sibling (child);

    gtk_widget_unparent (child);
    child = next;
  }

  gtk_accessible_update_property (GTK_ACCESSIBLE (self),
                                  GTK_ACCESSIBLE_PROPERTY_VALUE_MAX, (double) self->n_workspaces,
                                  GTK_ACCESSIBLE_PROPERTY_VALUE_NOW, (double) self->current + 1,
                                  -1);
}

static void
adw_workspace_indicator_dispose (GObject *object)
{
  GtkWidget *child;

  while ((child = gtk_widget_get_first_child (GTK_WIDGET (object))))
    gtk_widget_unparent (child);

  G_OBJECT_CLASS (adw_workspace_indicator_parent_class)->dispose (object);
}

static void
adw_workspace_indicator_get_property (GObject    *object,
                                      guint       prop_id,
                                      GValue     *value,
                                      GParamSpec *pspec)
{
  AdwWorkspaceIndicator *self = ADW_WORKSPACE_INDICATOR (object);

  switch (prop_id) {
  case PROP_N_WORKSPACES:
    g_value_set_uint (value, self->n_workspaces);
    break;
  case PROP_CURRENT:
    g_value_set_uint (value, self->current);
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adw_workspace_indicator_set_property (GObject      *object,
                                      guint         prop_id,
                                      const GValue *value,
                                      GParamSpec   *pspec)
{
  AdwWorkspaceIndicator *self = ADW_WORKSPACE_INDICATOR (object);

  switch (prop_id) {
  case PROP_N_WORKSPACES:
    adw_workspace_indicator_set_n_workspaces (self, g_value_get_uint (value));
    break;
  case PROP_CURRENT:
    adw_workspace_indicator_set_current (self, g_value_get_uint (value));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adw_workspace_indicator_class_init (AdwWorkspaceIndicatorClass *klass)
{
  GObjectClass *object_class = G_OBJECT_CLASS (klass);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  object_class->dispose = adw_workspace_indicator_dispose;
  object_class->get_property = adw_workspace_indicator_get_property;
  object_class->set_property = adw_workspace_indicator_set_property;

  /**
   * AdwWorkspaceIndicator:n-workspaces:
   *
   * How many workspaces to show (at least one).
   */
  props[PROP_N_WORKSPACES] =
    g_param_spec_uint ("n-workspaces", NULL, NULL,
                       1, G_MAXUINT, 1,
                       G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

  /**
   * AdwWorkspaceIndicator:current:
   *
   * The current workspace (0-based), shown as the wide pill.
   */
  props[PROP_CURRENT] =
    g_param_spec_uint ("current", NULL, NULL,
                       0, G_MAXUINT, 0,
                       G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

  g_object_class_install_properties (object_class, LAST_PROP, props);

  gtk_widget_class_set_layout_manager_type (widget_class, GTK_TYPE_BOX_LAYOUT);
  gtk_widget_class_set_css_name (widget_class, "workspace-indicator");
  gtk_widget_class_set_accessible_role (widget_class, GTK_ACCESSIBLE_ROLE_METER);
}

static void
adw_workspace_indicator_init (AdwWorkspaceIndicator *self)
{
  GtkLayoutManager *layout = gtk_widget_get_layout_manager (GTK_WIDGET (self));

  gtk_box_layout_set_spacing (GTK_BOX_LAYOUT (layout), 5);
  self->n_workspaces = 1;
  sync_dots (self);
}

/**
 * adw_workspace_indicator_new:
 *
 * Creates a new `AdwWorkspaceIndicator`.
 *
 * Returns: the newly created `AdwWorkspaceIndicator`
 */
GtkWidget *
adw_workspace_indicator_new (void)
{
  return g_object_new (ADW_TYPE_WORKSPACE_INDICATOR, NULL);
}

guint
adw_workspace_indicator_get_n_workspaces (AdwWorkspaceIndicator *self)
{
  g_return_val_if_fail (ADW_IS_WORKSPACE_INDICATOR (self), 0);

  return self->n_workspaces;
}

void
adw_workspace_indicator_set_n_workspaces (AdwWorkspaceIndicator *self,
                                          guint                  n_workspaces)
{
  g_return_if_fail (ADW_IS_WORKSPACE_INDICATOR (self));

  n_workspaces = MAX (n_workspaces, 1);

  if (self->n_workspaces == n_workspaces)
    return;

  self->n_workspaces = n_workspaces;
  sync_dots (self);

  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_N_WORKSPACES]);
}

guint
adw_workspace_indicator_get_current (AdwWorkspaceIndicator *self)
{
  g_return_val_if_fail (ADW_IS_WORKSPACE_INDICATOR (self), 0);

  return self->current;
}

void
adw_workspace_indicator_set_current (AdwWorkspaceIndicator *self,
                                     guint                  current)
{
  g_return_if_fail (ADW_IS_WORKSPACE_INDICATOR (self));

  if (self->current == current)
    return;

  self->current = current;
  sync_dots (self);

  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_CURRENT]);
}
