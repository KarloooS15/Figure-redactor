#include "copy.h"
#include "clipboard.h"

Copy::Copy(const Container& state, QClipboard& clipboard):
    state(state), clipboard(clipboard){}

QString Copy::getCommandName() const{
    return QStringLiteral("Копирование");
}

bool Copy::execute(){
    return StateClipboard::copy_to_buffer(state, clipboard, false);
}

void Copy::unexecute(){}
