#pragma once
#include <Qt>
#include <memory>

class Command;
class Container;
class Factory;
class QPointF;
class QRectF;
class QUuid;
enum class Tools;

bool isArrowTool(Tools current_tool);
bool clearArrowStart(const Container& state, QUuid& arrow_start);

std::unique_ptr<Command> createArrowCommand(Container& state, Tools current_tool, const QUuid& end_id, QUuid& arrow_start);
std::unique_ptr<Command> createMouseCommand(Container& state, const Factory& factory, Tools current_tool, const QPointF& current_point, Qt::KeyboardModifiers modifiers, const QRectF& borders, QUuid& arrow_start);
std::unique_ptr<Command> createKeyCommand(Container& state, int key, Qt::KeyboardModifiers modifiers, const QRectF& borders);
std::unique_ptr<Command> createSetBordersCommand(Container& state, const QRectF& borders);
