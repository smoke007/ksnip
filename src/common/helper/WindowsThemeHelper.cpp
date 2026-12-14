/*
 * Copyright (C) 2026 smoke <https://github.com/smoke007>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#include "WindowsThemeHelper.h"

#include <QEvent>
#include <QSettings>
#include <QTimer>
#include <QWidget>
#include <QApplication>

#include <windows.h>
#include <dwmapi.h>

namespace {

// DWMWA_USE_IMMERSIVE_DARK_MODE is not exposed by the Windows SDK headers,
// hence the local constants. It was introduced with Windows 10 1809 as
// attribute 19 and moved to attribute 20 with Windows 10 20H1. Trying the
// current value first and falling back to the legacy one covers both.
constexpr DWORD UseImmersiveDarkMode = 20;
constexpr DWORD UseImmersiveDarkModeLegacy = 19;

}

WindowsThemeHelper::WindowsThemeHelper(bool dark, QObject *parent) :
	QObject(parent),
	mDark(dark)
{
}

void WindowsThemeHelper::setDark(bool dark)
{
	mDark = dark;

	for (auto window : QApplication::topLevelWidgets()) {
		if (window->isWindow()) {
			applyTitleBarTheme(window, mDark);
		}
	}
}

bool WindowsThemeHelper::systemUsesDarkTheme()
{
	// Keep the platform colors when a high contrast theme is active, the
	// accessibility setting takes precedence over the dark mode preference.
	HIGHCONTRASTW highContrast = {};
	highContrast.cbSize = sizeof(highContrast);
	if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, static_cast<UINT>(sizeof(highContrast)), &highContrast, 0)
		&& (highContrast.dwFlags & HCF_HIGHCONTRASTON) != 0) {
		return false;
	}

	const QSettings personalize(
		QStringLiteral("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize"),
		QSettings::NativeFormat);
	return personalize.value(QStringLiteral("AppsUseLightTheme"), 1).toInt() == 0;
}

bool WindowsThemeHelper::eventFilter(QObject *watched, QEvent *event)
{
	const auto type = event->type();
	if (type != QEvent::WinIdChange && type != QEvent::Show && type != QEvent::WindowActivate) {
		return QObject::eventFilter(watched, event);
	}

	auto window = qobject_cast<QWidget *>(watched);
	if (window == nullptr || !window->isWindow()) {
		return QObject::eventFilter(watched, event);
	}

	if (type == QEvent::WinIdChange) {
		applyTitleBarTheme(window, mDark);
	} else {
		// At Show time the HWND exists but Qt has not mapped or activated the
		// window yet; the immersive dark mode attribute set here is reset when
		// the frame is first shown. Re-apply once the event loop returns and
		// again after activation, so a dark theme survives an application
		// restart as well as a live switch.
		QTimer::singleShot(0, window, [this, window]() {
			applyTitleBarTheme(window, mDark);
		});
		QTimer::singleShot(250, window, [this, window]() {
			applyTitleBarTheme(window, mDark);
		});
	}

	return QObject::eventFilter(watched, event);
}

void WindowsThemeHelper::applyTitleBarTheme(QWidget *window, bool dark)
{
	const auto handle = reinterpret_cast<HWND>(window->winId());
	const auto value = dark ? TRUE : FALSE;

	// The dark title bar is only a hint to the window manager. Unsupported
	// Windows versions (pre 1809) reject both attributes and keep the default
	// frame, so a failure here is not an error.
	if (FAILED(DwmSetWindowAttribute(handle, UseImmersiveDarkMode, &value, sizeof(value)))) {
		DwmSetWindowAttribute(handle, UseImmersiveDarkModeLegacy, &value, sizeof(value));
	}
}
