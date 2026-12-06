// Vita3K emulator project
// Copyright (C) 2026 Vita3K team
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License along
// with this program; if not, write to the Free Software Foundation, Inc.,
// 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

#pragma once

#include <ctrl/state.h>
#include <emuenv/state.h>
#include <input/physical_key.h>

#include <array>
#include <functional>
#include <vector>

// The controller-hotkey-* options hold an SDL_GamepadButton value, -1 when unbound, or one of these for an analog
// trigger pressed past half of its travel
enum ControllerHotkeyTrigger : int {
    CONTROLLER_HOTKEY_LEFT_TRIGGER = 100,
    CONTROLLER_HOTKEY_RIGHT_TRIGGER = 101,
};

// What a controller hotkey does, the frontend carries it out
enum class ControllerHotkey {
    // Stop the app, like keyboard-gui-exit
    Exit,
    // Open the pause menu, like the PS button of the controller
    PauseMenu,
    // Show or hide the performance overlay
    PerformanceOverlay,
};

// Reads the controllers and returns the hotkeys pressed since the last call: an action button pressed while the
// controller-hotkey-modifier button is held. The action buttons used this way are not reported to the app.
std::vector<ControllerHotkey> poll_controller_hotkeys(EmuEnvState &emuenv);

std::array<ControllerBinding, 15> get_controller_bindings_ext(EmuEnvState &emuenv);
SceCtrlExternalInputMode get_type_of_controller(CtrlState &state, int port);
// Reads the pad the way sceCtrlPeekBufferPositive does, without a guest call.
SceUInt32 ctrl_peek_buttons(EmuEnvState &emuenv, int port);
int ctrl_get(const SceUID thread_id, EmuEnvState &emuenv, int port, SceCtrlData2 *pData, SceUInt32 count, bool negative, bool is_peek, bool is_v2, bool from_ext);
void refresh_controllers(CtrlState &state, EmuEnvState &emuenv);
void update_keyboard_state(EmuEnvState &emuenv, const std::function<bool(input::PhysicalKeyCode)> &key_held);
