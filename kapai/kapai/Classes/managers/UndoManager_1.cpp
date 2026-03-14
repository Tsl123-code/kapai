#include "managers/UndoManager.h"

void UndoManager::push(const UndoRecord& record)
{
    _records.push_back(record);
}

bool UndoManager::canUndo() const
{
    return !_records.empty();
}

UndoRecord UndoManager::pop()
{
    UndoRecord record;
    if (_records.empty())
    {
        return record;
    }
    record = _records.back();
    _records.pop_back();
    return record;
}

void UndoManager::clear()
{
    _records.clear();
}