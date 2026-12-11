/*
 * Copyright (C) 2026 SplashOS
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#pragma once

#if !defined(_ADWAITA_INSIDE) && !defined(ADWAITA_COMPILATION)
#error "Only <adwaita.h> can be included directly."
#endif

#include "adw-version.h"

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define ADW_TYPE_FEATURE_TOGGLE (adw_feature_toggle_get_type())

ADW_AVAILABLE_IN_1_6
G_DECLARE_FINAL_TYPE (AdwFeatureToggle, adw_feature_toggle, ADW, FEATURE_TOGGLE, GtkWidget)

ADW_AVAILABLE_IN_1_6
GtkWidget *adw_feature_toggle_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADW_AVAILABLE_IN_1_6
const char *adw_feature_toggle_get_icon_name (AdwFeatureToggle *self);
ADW_AVAILABLE_IN_1_6
void        adw_feature_toggle_set_icon_name (AdwFeatureToggle *self,
                                              const char       *icon_name);

ADW_AVAILABLE_IN_1_6
const char *adw_feature_toggle_get_title (AdwFeatureToggle *self);
ADW_AVAILABLE_IN_1_6
void        adw_feature_toggle_set_title (AdwFeatureToggle *self,
                                          const char       *title);

ADW_AVAILABLE_IN_1_6
const char *adw_feature_toggle_get_subtitle (AdwFeatureToggle *self);
ADW_AVAILABLE_IN_1_6
void        adw_feature_toggle_set_subtitle (AdwFeatureToggle *self,
                                             const char       *subtitle);

ADW_AVAILABLE_IN_1_6
gboolean adw_feature_toggle_get_active (AdwFeatureToggle *self);
ADW_AVAILABLE_IN_1_6
void     adw_feature_toggle_set_active (AdwFeatureToggle *self,
                                        gboolean          active);

ADW_AVAILABLE_IN_1_6
gboolean adw_feature_toggle_get_has_menu (AdwFeatureToggle *self);
ADW_AVAILABLE_IN_1_6
void     adw_feature_toggle_set_has_menu (AdwFeatureToggle *self,
                                          gboolean          has_menu);

G_END_DECLS
