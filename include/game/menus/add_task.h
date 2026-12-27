#ifndef GAME_MENUS_ADD_TASK_H
#define GAME_MENUS_ADD_TASK_H

/*
 * How a menu adds a task that calls one of its methods in every frame. The original had one inline function for this, so each
 * original file has a copy of it for its menu.
 */

#include "game/menus/parts.h"

/* MenuTask::methodKind */
enum MenuTaskKind { TASK_NONE = -1, TASK_FUNCTION = 0, TASK_METHOD = 2 };

extern "C" {
void *_Znwj(u32);
void Task_construct(MenuTask *task);     /* constructor */
void Task_setName(MenuTask *task, const char *name);
void TaskList_add(MenuTaskList *list, MenuTask *task, s32 priority);
}

/* matching device: MenuTask::method seen from the start of the task, so that the number of the level is added to the address
 * of the task first. */
struct MenuTaskMethodView {
    u8 pad000[0x284];
    MenuTask::Method method;
};

/* Lets a new task call this method of the menu, from step 0. */
template <class Menu>
static inline void setTaskMethod(MenuTask *task, Menu *menu, void (Menu::*method)(MenuTask *))
{
    s32 level = task->level;
    MenuTaskMethodView *view = (MenuTaskMethodView *)((u8 *)task + level * sizeof(MenuTask::Method));
    task->methodKind[level] = TASK_METHOD;
    view->method.object = menu;
    task->step[level][task->depth[level]] = 0;
    task->frames[level][task->depth[level]] = 0;
    (void (Menu::*&)(MenuTask *))view->method = method;
}

/* The body of X_addTask of a menu: a macro, because the original has it once inside a function and once as a function. */
#define ADD_TASK_BODY(menu, name, method, priority) \
    MenuTask *task = (MenuTask *)_Znwj(sizeof(MenuTask)); \
    Task_construct(task); \
    if (task) { \
        setTaskMethod(task, menu, method); \
        Task_setName(task, name); \
        TaskList_add(menu, task, priority); \
    } \
    return task

#endif
