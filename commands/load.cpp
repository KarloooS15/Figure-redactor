#include "load.h"
#include "container.h"
#include <QFileInfo>
#include <utility>

Load::Load(Container& state, const Factory& factory, const QString& file_name, const QRectF& borders):
    state(state), factory(factory), file_name(file_name), borders(borders){}

Load::~Load() = default;

QString Load::getCommandName() const{
    return QStringLiteral("Загрузка файла %1").arg(QFileInfo(file_name).fileName());
}

bool Load::execute(){
    auto replace_container = std::make_unique<Container>();
    replace_container->setDefaultColor(state.getDefaultColor());
    if (!replace_container->loadContainer(file_name, factory)){
        return false;
    }

    replace_container->setToBorders(borders);
    state.swapContainer(*replace_container);
    prev_container = std::move(replace_container);
    return true;
}

void Load::unexecute(){
    state.swapContainer(*prev_container);
}
