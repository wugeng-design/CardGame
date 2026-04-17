#include "CommandManager.h"

CommandManager::CommandManager() {}
CommandManager::~CommandManager() {}

bool CommandManager::executeCommand(std::unique_ptr<Command> command)
{
    if (!command) return false;
    if (command->execute()) {
        _undoStack.push(std::move(command));
        return true;
    }
    return false;
}

bool CommandManager::undoLastCommand()
{
    if (!canUndo()) return false;
    auto& command = _undoStack.top();
    bool result = command->undo();
    if (result) _undoStack.pop();
    return result;
}

bool CommandManager::canUndo() const { return !_undoStack.empty(); }
int CommandManager::getUndoCount() const { return static_cast<int>(_undoStack.size()); }

void CommandManager::clearHistory()
{
    while (!_undoStack.empty()) _undoStack.pop();
}

std::string CommandManager::getLastCommandDescription() const
{
    if (_undoStack.empty()) return "";
    return _undoStack.top()->getDescription();
}
