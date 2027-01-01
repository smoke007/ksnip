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

#ifndef KSNIP_THEMEDICONENGINE_H
#define KSNIP_THEMEDICONENGINE_H

#include <QIconEngine>
#include <QPixmap>
#include <QString>
#include <QtGlobal>

// Resolves the light or dark icon variant when the icon is painted instead of
// when it is created, so icons created before a theme change follow the new
// palette without being reloaded by every widget.
class ThemedIconEngine : public QIconEngine
{
public:
	explicit ThemedIconEngine(QString iconName);
	~ThemedIconEngine() override = default;

	QIconEngine *clone() const override;
	void paint(QPainter *painter, const QRect &rect, QIcon::Mode mode, QIcon::State state) override;
	QPixmap pixmap(const QSize &size, QIcon::Mode mode, QIcon::State state) override;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
	QList<QSize> availableSizes(QIcon::Mode mode, QIcon::State state) override;
#else
	QList<QSize> availableSizes(QIcon::Mode mode, QIcon::State state) const override;
#endif
	QString key() const override;

private:
	QString resourcePath() const;

	QString mIconName;
};

#endif // KSNIP_THEMEDICONENGINE_H
