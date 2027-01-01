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

#include "ThemedIconEngine.h"

#include <QApplication>
#include <QPainter>
#include <QPalette>

#include <utility>

namespace {

constexpr qreal DarkIconLumaThreshold = 0.4;

bool usesDarkIcons()
{
	const auto color = QApplication::palette().window().color();
	const auto luma = 0.2126 * color.redF() + 0.7152 * color.greenF() + 0.0722 * color.blueF();
	// The dark icon set is meant for light backgrounds.
	return luma > DarkIconLumaThreshold;
}

} // namespace

ThemedIconEngine::ThemedIconEngine(QString iconName) :
	mIconName(std::move(iconName))
{
}

QIconEngine *ThemedIconEngine::clone() const
{
	return new ThemedIconEngine(mIconName);
}

void ThemedIconEngine::paint(QPainter *painter, const QRect &rect, QIcon::Mode mode, QIcon::State state)
{
	const auto iconPixmap = pixmap(rect.size(), mode, state);
	painter->drawPixmap(rect, iconPixmap, iconPixmap.rect());
}

QPixmap ThemedIconEngine::pixmap(const QSize &size, QIcon::Mode mode, QIcon::State state)
{
	Q_UNUSED(mode)
	Q_UNUSED(state)

	QPixmap iconPixmap(resourcePath());
	if (iconPixmap.isNull() || size.isEmpty()) {
		return iconPixmap;
	}

	return iconPixmap.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
QList<QSize> ThemedIconEngine::availableSizes(QIcon::Mode mode, QIcon::State state)
#else
QList<QSize> ThemedIconEngine::availableSizes(QIcon::Mode mode, QIcon::State state) const
#endif
{
	Q_UNUSED(mode)
	Q_UNUSED(state)
	return {};
}

QString ThemedIconEngine::key() const
{
	return QLatin1String("themed:") + mIconName;
}

QString ThemedIconEngine::resourcePath() const
{
	const auto prefix = usesDarkIcons() ? QLatin1String("dark/") : QLatin1String("light/");
	return QLatin1String(":/icons/") + prefix + mIconName;
}
