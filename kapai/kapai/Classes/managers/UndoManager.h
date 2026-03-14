#ifndef UNDO_MANAGER_H
#define UNDO_MANAGER_H

#include <vector>
#include "models/UndoModel.h"

/**
 * Manages undo records for reversible operations.
 */
class UndoManager
{
public:
    void push(const UndoRecord& record);
    bool canUndo() const;
    UndoRecord pop();
    void clear();

private:
    std::vector<UndoRecord> _records;
};

#endif