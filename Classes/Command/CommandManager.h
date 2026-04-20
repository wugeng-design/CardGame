#ifndef __COMMAND_MANAGER_H__
#define __COMMAND_MANAGER_H__

#include "Command.h"
#include <memory>
#include <stack>

class CommandManager
{
public:
    CommandManager();
    ~CommandManager();
    
    bool executeCommand(std::unique_ptr<Command> command);
    bool undoLastCommand();
    bool canUndo() const;
    int getUndoCount() const;
    void clearHistory();
    std::string getLastCommandDescription() const;
    const std::stack<std::unique_ptr<Command>>& getUndoStack() const { return _undoStack; }

private:
    std::stack<std::unique_ptr<Command>> _undoStack;
};

#endif
