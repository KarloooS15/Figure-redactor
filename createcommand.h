#pragma once
#include <Qt>
#include <memory>

class Command;
class Container;
class Factory;
class QPointF;
class QRectF;
enum class Tools;

std::unique_ptr<Command> createMouseCommand(Container& state, const Factory& factory, Tools current_tool, const QPointF& current_point, Qt::KeyboardModifiers modifiers, const QRectF& borders);
std::unique_ptr<Command> createKeyCommand(Container& state, int key, Qt::KeyboardModifiers modifiers, const QRectF& borders);
std::unique_ptr<Command> createSetBordersCommand(Container& state, const QRectF& borders);
