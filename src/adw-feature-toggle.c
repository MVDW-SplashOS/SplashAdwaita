/*
 * Copyright (C) 2026 SplashOS
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include "config.h"

#include "adw-feature-toggle.h"

/**
 * AdwFeatureToggle:
 *
 * A quick settings tile: an icon, a title and an optional subtitle on a
 * pill that toggles a feature on and off, with an optional arrow that opens
 * the feature's menu (Wi-Fi networks, Bluetooth devices, ...).
 *
 * The [signal@FeatureToggle::toggled] signal is only emitted when the user
 * clicks the tile, never when [property@FeatureToggle:active] is set from
 * code, so a toggle can follow the system state without echoing it back.
 *
 * ## CSS nodes
 *
 * ```
 * feature-toggle[.active][.has-menu]
 * ├── button.main
 * │   ╰── box
 * │       ├── image
 * │       ╰── box
 * │           ├── label.title
 * │           ╰── label.subtitle
 * ╰── button.menu
 * ```
 *
 * Since: 1.6 (SplashOS)
 */

struct _AdwFeatureToggle
{
  GtkWidget parent_instance;

  GtkWidget *box;
  GtkWidget *main_button;
  GtkWidget *image;
  GtkWidget *title_label;
  GtkWidget *subtitle_label;
  GtkWidget *menu_button;

  gboolean active;
};

G_DEFINE_FINAL_TYPE (AdwFeatureToggle, adw_feature_toggle, GTK_TYPE_WIDGET)

enum {
  PROP_0,
  PROP_ICON_NAME,
  PROP_TITLE,
  PROP_SUBTITLE,
  PROP_ACTIVE,
  PROP_HAS_MENU,
  LAST_PROP,
};

static GParamSpec *props[LAST_PROP];

enum {
  SIGNAL_TOGGLED,
  SIGNAL_MENU_ACTIVATED,
  SIGNAL_LAST_SIGNAL,
};

static guint signals[SIGNAL_LAST_SIGNAL];

static void
update_active (AdwFeatureToggle *self)
{
  if (self->active)
    gtk_widget_add_css_class (GTK_WIDGET (self), "active");
  else
    gtk_widget_remove_css_class (GTK_WIDGET (self), "active");

  gtk_accessible_update_state (GTK_ACCESSIBLE (self->main_button),
                               GTK_ACCESSIBLE_STATE_PRESSED,
                               self->active ? GTK_ACCESSIBLE_TRISTATE_TRUE
                                            : GTK_ACCESSIBLE_TRISTATE_FALSE,
                               -1);
}

static void
main_clicked_cb (AdwFeatureToggle *self)
{
  adw_feature_toggle_set_active (self, !self->active);
  g_signal_emit (self, signals[SIGNAL_TOGGLED], 0);
}

static void
menu_clicked_cb (AdwFeatureToggle *self)
{
  g_signal_emit (self, signals[SIGNAL_MENU_ACTIVATED], 0);
}

static void
adw_feature_toggle_dispose (GObject *object)
{
  AdwFeatureToggle *self = ADW_FEATURE_TOGGLE (object);

  g_clear_pointer (&self->box, gtk_widget_unparent);

  G_OBJECT_CLASS (adw_feature_toggle_parent_class)->dispose (object);
}

static void
adw_feature_toggle_get_property (GObject    *object,
                                 guint       prop_id,
                                 GValue     *value,
                                 GParamSpec *pspec)
{
  AdwFeatureToggle *self = ADW_FEATURE_TOGGLE (object);

  switch (prop_id) {
  case PROP_ICON_NAME:
    g_value_set_string (value, adw_feature_toggle_get_icon_name (self));
    break;
  case PROP_TITLE:
    g_value_set_string (value, adw_feature_toggle_get_title (self));
    break;
  case PROP_SUBTITLE:
    g_value_set_string (value, adw_feature_toggle_get_subtitle (self));
    break;
  case PROP_ACTIVE:
    g_value_set_boolean (value, adw_feature_toggle_get_active (self));
    break;
  case PROP_HAS_MENU:
    g_value_set_boolean (value, adw_feature_toggle_get_has_menu (self));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adw_feature_toggle_set_property (GObject      *object,
                                 guint         prop_id,
                                 const GValue *value,
                                 GParamSpec   *pspec)
{
  AdwFeatureToggle *self = ADW_FEATURE_TOGGLE (object);

  switch (prop_id) {
  case PROP_ICON_NAME:
    adw_feature_toggle_set_icon_name (self, g_value_get_string (value));
    break;
  case PROP_TITLE:
    adw_feature_toggle_set_title (self, g_value_get_string (value));
    break;
  case PROP_SUBTITLE:
    adw_feature_toggle_set_subtitle (self, g_value_get_string (value));
    break;
  case PROP_ACTIVE:
    adw_feature_toggle_set_active (self, g_value_get_boolean (value));
    break;
  case PROP_HAS_MENU:
    adw_feature_toggle_set_has_menu (self, g_value_get_boolean (value));
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
  }
}

static void
adw_feature_toggle_class_init (AdwFeatureToggleClass *klass)
{
  GObjectClass *object_class = G_OBJECT_CLASS (klass);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  object_class->dispose = adw_feature_toggle_dispose;
  object_class->get_property = adw_feature_toggle_get_property;
  object_class->set_property = adw_feature_toggle_set_property;

  /**
   * AdwFeatureToggle:icon-name:
   *
   * The icon shown before the title.
   */
  props[PROP_ICON_NAME] =
    g_param_spec_string ("icon-name", NULL, NULL,
                         NULL,
                         G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

  /**
   * AdwFeatureToggle:title:
   *
   * The feature's name, e.g. "Wi-Fi".
   */
  props[PROP_TITLE] =
    g_param_spec_string ("title", NULL, NULL,
                         "",
                         G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

  /**
   * AdwFeatureToggle:subtitle:
   *
   * The state below the title, e.g. the connected network. Hidden when
   * empty.
   */
  props[PROP_SUBTITLE] =
    g_param_spec_string ("subtitle", NULL, NULL,
                         "",
                         G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

  /**
   * AdwFeatureToggle:active:
   *
   * Whether the feature is on (the tile uses the accent color).
   */
  props[PROP_ACTIVE] =
    g_param_spec_boolean ("active", NULL, NULL,
                          FALSE,
                          G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

  /**
   * AdwFeatureToggle:has-menu:
   *
   * Whether the tile has an arrow that opens the feature's menu.
   */
  props[PROP_HAS_MENU] =
    g_param_spec_boolean ("has-menu", NULL, NULL,
                          FALSE,
                          G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS | G_PARAM_EXPLICIT_NOTIFY);

  g_object_class_install_properties (object_class, LAST_PROP, props);

  /**
   * AdwFeatureToggle::toggled:
   *
   * Emitted when the user clicks the tile; [property@FeatureToggle:active]
   * already has the new value.
   */
  signals[SIGNAL_TOGGLED] =
    g_signal_new ("toggled",
                  G_TYPE_FROM_CLASS (klass),
                  G_SIGNAL_RUN_LAST,
                  0,
                  NULL, NULL, NULL,
                  G_TYPE_NONE,
                  0);

  /**
   * AdwFeatureToggle::menu-activated:
   *
   * Emitted when the user clicks the arrow.
   */
  signals[SIGNAL_MENU_ACTIVATED] =
    g_signal_new ("menu-activated",
                  G_TYPE_FROM_CLASS (klass),
                  G_SIGNAL_RUN_LAST,
                  0,
                  NULL, NULL, NULL,
                  G_TYPE_NONE,
                  0);

  gtk_widget_class_set_layout_manager_type (widget_class, GTK_TYPE_BIN_LAYOUT);
  gtk_widget_class_set_css_name (widget_class, "feature-toggle");
}

static void
adw_feature_toggle_init (AdwFeatureToggle *self)
{
  GtkWidget *content, *labels;

  self->box = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
  gtk_widget_set_parent (self->box, GTK_WIDGET (self));

  self->image = gtk_image_new ();
  gtk_widget_set_visible (self->image, FALSE);

  self->title_label = gtk_label_new ("");
  gtk_label_set_xalign (GTK_LABEL (self->title_label), 0);
  gtk_label_set_ellipsize (GTK_LABEL (self->title_label), PANGO_ELLIPSIZE_END);
  gtk_widget_add_css_class (self->title_label, "title");

  self->subtitle_label = gtk_label_new ("");
  gtk_label_set_xalign (GTK_LABEL (self->subtitle_label), 0);
  gtk_label_set_ellipsize (GTK_LABEL (self->subtitle_label), PANGO_ELLIPSIZE_END);
  gtk_widget_add_css_class (self->subtitle_label, "subtitle");
  gtk_widget_set_visible (self->subtitle_label, FALSE);

  labels = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_widget_set_valign (labels, GTK_ALIGN_CENTER);
  gtk_box_append (GTK_BOX (labels), self->title_label);
  gtk_box_append (GTK_BOX (labels), self->subtitle_label);

  content = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 10);
  gtk_box_append (GTK_BOX (content), self->image);
  gtk_box_append (GTK_BOX (content), labels);

  self->main_button = gtk_button_new ();
  gtk_button_set_child (GTK_BUTTON (self->main_button), content);
  gtk_widget_set_hexpand (self->main_button, TRUE);
  gtk_widget_add_css_class (self->main_button, "main");
  g_signal_connect_swapped (self->main_button, "clicked",
                            G_CALLBACK (main_clicked_cb), self);
  gtk_box_append (GTK_BOX (self->box), self->main_button);

  self->menu_button = gtk_button_new_from_icon_name ("go-next-symbolic");
  gtk_widget_add_css_class (self->menu_button, "menu");
  gtk_widget_set_visible (self->menu_button, FALSE);
  g_signal_connect_swapped (self->menu_button, "clicked",
                            G_CALLBACK (menu_clicked_cb), self);
  gtk_box_append (GTK_BOX (self->box), self->menu_button);

  update_active (self);
}

/**
 * adw_feature_toggle_new:
 *
 * Creates a new `AdwFeatureToggle`.
 *
 * Returns: the newly created `AdwFeatureToggle`
 */
GtkWidget *
adw_feature_toggle_new (void)
{
  return g_object_new (ADW_TYPE_FEATURE_TOGGLE, NULL);
}

const char *
adw_feature_toggle_get_icon_name (AdwFeatureToggle *self)
{
  g_return_val_if_fail (ADW_IS_FEATURE_TOGGLE (self), NULL);

  return gtk_image_get_icon_name (GTK_IMAGE (self->image));
}

void
adw_feature_toggle_set_icon_name (AdwFeatureToggle *self,
                                  const char       *icon_name)
{
  g_return_if_fail (ADW_IS_FEATURE_TOGGLE (self));

  if (!g_strcmp0 (adw_feature_toggle_get_icon_name (self), icon_name))
    return;

  gtk_image_set_from_icon_name (GTK_IMAGE (self->image), icon_name);
  gtk_widget_set_visible (self->image, icon_name && *icon_name);

  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_ICON_NAME]);
}

const char *
adw_feature_toggle_get_title (AdwFeatureToggle *self)
{
  g_return_val_if_fail (ADW_IS_FEATURE_TOGGLE (self), NULL);

  return gtk_label_get_label (GTK_LABEL (self->title_label));
}

void
adw_feature_toggle_set_title (AdwFeatureToggle *self,
                              const char       *title)
{
  g_return_if_fail (ADW_IS_FEATURE_TOGGLE (self));

  if (!g_strcmp0 (adw_feature_toggle_get_title (self), title ? title : ""))
    return;

  gtk_label_set_label (GTK_LABEL (self->title_label), title ? title : "");
  gtk_accessible_update_property (GTK_ACCESSIBLE (self->main_button),
                                  GTK_ACCESSIBLE_PROPERTY_LABEL, title ? title : "",
                                  -1);

  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_TITLE]);
}

const char *
adw_feature_toggle_get_subtitle (AdwFeatureToggle *self)
{
  g_return_val_if_fail (ADW_IS_FEATURE_TOGGLE (self), NULL);

  return gtk_label_get_label (GTK_LABEL (self->subtitle_label));
}

void
adw_feature_toggle_set_subtitle (AdwFeatureToggle *self,
                                 const char       *subtitle)
{
  g_return_if_fail (ADW_IS_FEATURE_TOGGLE (self));

  if (!g_strcmp0 (adw_feature_toggle_get_subtitle (self), subtitle ? subtitle : ""))
    return;

  gtk_label_set_label (GTK_LABEL (self->subtitle_label), subtitle ? subtitle : "");
  gtk_widget_set_visible (self->subtitle_label, subtitle && *subtitle);

  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_SUBTITLE]);
}

gboolean
adw_feature_toggle_get_active (AdwFeatureToggle *self)
{
  g_return_val_if_fail (ADW_IS_FEATURE_TOGGLE (self), FALSE);

  return self->active;
}

void
adw_feature_toggle_set_active (AdwFeatureToggle *self,
                               gboolean          active)
{
  g_return_if_fail (ADW_IS_FEATURE_TOGGLE (self));

  active = !!active;

  if (self->active == active)
    return;

  self->active = active;
  update_active (self);

  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_ACTIVE]);
}

gboolean
adw_feature_toggle_get_has_menu (AdwFeatureToggle *self)
{
  g_return_val_if_fail (ADW_IS_FEATURE_TOGGLE (self), FALSE);

  return gtk_widget_get_visible (self->menu_button);
}

void
adw_feature_toggle_set_has_menu (AdwFeatureToggle *self,
                                 gboolean          has_menu)
{
  g_return_if_fail (ADW_IS_FEATURE_TOGGLE (self));

  has_menu = !!has_menu;

  if (adw_feature_toggle_get_has_menu (self) == has_menu)
    return;

  gtk_widget_set_visible (self->menu_button, has_menu);

  if (has_menu)
    gtk_widget_add_css_class (GTK_WIDGET (self), "has-menu");
  else
    gtk_widget_remove_css_class (GTK_WIDGET (self), "has-menu");

  g_object_notify_by_pspec (G_OBJECT (self), props[PROP_HAS_MENU]);
}
