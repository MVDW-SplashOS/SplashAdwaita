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

#define ADW_TYPE_WORKSPACE_INDICATOR (adw_workspace_indicator_get_type())

ADW_AVAILABLE_IN_1_6
G_DECLARE_FINAL_TYPE (AdwWorkspaceIndicator, adw_workspace_indicator, ADW, WORKSPACE_INDICATOR, GtkWidget)

ADW_AVAILABLE_IN_1_6
GtkWidget *adw_workspace_indicator_new (void) G_GNUC_WARN_UNUSED_RESULT;

ADW_AVAILABLE_IN_1_6
guint adw_workspace_indicator_get_n_workspaces (AdwWorkspaceIndicator *self);
ADW_AVAILABLE_IN_1_6
void  adw_workspace_indicator_set_n_workspaces (AdwWorkspaceIndicator *self,
                                                guint                  n_workspaces);

ADW_AVAILABLE_IN_1_6
guint adw_workspace_indicator_get_current (AdwWorkspaceIndicator *self);
ADW_AVAILABLE_IN_1_6
void  adw_workspace_indicator_set_current (AdwWorkspaceIndicator *self,
                                           guint                  current);

G_END_DECLS
