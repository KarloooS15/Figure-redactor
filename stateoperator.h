#pragma once

#include <memory>
#include <vector>

class Container;
class Factory;
class Object;
class QClipboard;

namespace SceneClipboard {
bool copySelection(const Container& scene, QClipboard& clipboard, bool includeIncidentLinks);
std::vector<std::unique_ptr<Object>> read(const Container& scene, const Factory& factory,
                                          const QClipboard& clipboard);
}
