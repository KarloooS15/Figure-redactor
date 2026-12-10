#include "cut.h"
#include "clipboard.h"

Cut::Cut(Container& state, QClipboard& clipboard):
    state(state), clipboard(clipboard), delete_command(state){}

QString Cut::getCommandName() const{
    return QStringLiteral("Вырезание");
}

bool Cut::execute(){
    return StateClipboard::copy_to_buffer(state, clipboard, true) && delete_command.execute();
}

void Cut::unexecute(){
    delete_command.unexecute();
}

bool Cut::haveChange() const{
    return delete_command.haveChange();
}
