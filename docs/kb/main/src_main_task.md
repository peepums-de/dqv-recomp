# main: The main program: src/main/task

[Back to the modules](../README.md)

### `src/main/task/DqvTask.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTask::DqvTask` | `0x0206e514` | Builds a task, clearing its state flags. |
| `DqvTask::~DqvTask` | `0x0206e52c` | Destructor of a task; it does nothing. |
| `DqvTask::run` | `0x0206e530` | Runs a task for one frame. The first time it calls start, every frame it calls update, and when the task reports it is finished it calls end, clears its flags and returns false; otherwise it returns true. |
| `DqvTask::start` | `0x0206e5a4` | The default start step of a task; empty, for each kind of task to fill in. |
| `DqvTask::end` | `0x0206e5a8` | The default end step of a task; empty. |
| `DqvTask::update` | `0x0206e5ac` | The default per frame step of a task; empty. |
| `DqvTask::isEnd` | `0x0206e5b0` | The default finished check of a task; says it is already finished. |
| `DqvTaskSwitcher::DqvTaskSwitcher` | `0x0206e5b8` | Builds a task switcher with no current task and no task queued or saved. |
| `DqvTaskSwitcher::~DqvTaskSwitcher` | `0x0206e5d8` | Destructor of the task switcher; it does nothing. |
| `DqvTaskSwitcher::reset` | `0x0206e5dc` | Puts the task switcher back to its empty state, with no current, previous, next or saved task. |
| `DqvTaskSwitcher::update` | `0x0206e5fc` | Each frame, updates the current task, then changes tasks if one was queued: it ends the old task and starts the new one. It also resumes a task that was put aside, once the interrupting task is over. |
| `DqvTaskSwitcher::set` | `0x0206e6bc` | Registers a task in the switcher under a number so it can be switched to later. |
| `DqvTaskSwitcher::setNext` | `0x0206e6c4` | Asks the task switcher to move to another game task (screen or mode) by id; the switch happens later, not at once. |
| `DqvTaskSwitcher::getId` | `0x0206e6cc` | Returns the id of the task the switcher is running now. |
| `DqvTaskSwitcher::isId` | `0x0206e6d4` | Tells whether the task running now has the given id. |
| `DqvTaskSwitcher::getPrevId` | `0x0206e6e8` | Returns the id of the task that ran before the current one. |
| `DqvTaskSwitcher::suspend` | `0x0206e6f0` | Pauses the current task by remembering its id, then asks for another task to run in its place (used to step into a temporary screen and come back). |
| `DqvTaskSwitcher::resume` | `0x0206e70c` | Brings back the task that was paused earlier and makes it the running one again. |
| `__sinit_0208d358` | `0x0208d358` | Start-up code that seems to build the global task switcher object once, before the game's main loop begins. |

### `src/main/task/DqvTaskList.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTaskList::DqvTaskList` | `0x0206e72c` | Creates an empty task list with its state flags cleared. |
| `DqvTaskList::~DqvTaskList` | `0x0206e744` | Task list destructor; does nothing. |
| `DqvTaskList::begin` | `0x0206e748` | Starts a task list: empties it, marks it as running, then lets the subclass fill it with its tasks. |
| `DqvTaskList::finish` | `0x0206e774` | Ends a task list: lets the subclass clean up, then clears the running mark. |
| `DqvTaskList::execute` | `0x0206e798` | Runs one step of a list of tasks that play one after another. Starts the list on first use, runs the current task each frame, moves to the next when it finishes, and closes the list after the last one. Returns whether the list is still going. |
| `DqvTaskList::clear` | `0x0206e858` | Empties a task list: clears its flags, goes back to the first slot and blanks all 32 task slots. |
| `DqvTaskList::set` | `0x0206e880` | Puts a task into the given slot of the list. |
| `DqvTaskList::onLastTask` | `0x0206e88c` | Hook called when the list runs past its last task; does nothing here, subclasses may use it to add more. |

### `src/main/task/ExecTask.cpp`

| Function | Address | What it does |
|---|---|---|
| `ExecTask::ExecTask` | `0x020237e8` | Creates a message-wait task (a step that shows a message and waits for it) with its flags cleared. |
| `ExecTask::~ExecTask` | `0x020237f8` | Destructor of the same message-wait task; the listing shows the same body as the constructor. |
| `ExecTask::execute` | `0x02023808` | Runs one frame of a message-wait task: the first call does the setup, later calls check whether the message is done, and when it is the task cleans up and reports it has finished. |
| `ExecTask::setup` | `0x02023844` | Starts the task by opening the battle message window and adding the first message. |
| `ExecTask::exec` | `0x02023854` | Each frame, checks whether the message has finished and if so marks the task as done. |
| `ExecTask::terminate` | `0x0202386c` | Forces the task to be marked as done. |
| `ExecTask::cleanup` | `0x02023878` | Clears the task's flags after it has finished. |
| `ExecTask::isEnd` | `0x02023880` | Tells whether the message has been fully shown. In battle it asks the battle's auto-advancing message system; elsewhere it asks the normal message window. |
| `ExecTaskManager::initialize` | `0x020238ac` | Sets up the manager that runs message-wait tasks by emptying its list. |
| `ExecTaskManager::terminate` | `0x020238b4` | Clears the manager's flags when it is shut down. |
| `ExecTaskManager::execute` | `0x020238bc` | Runs one frame of the manager: initialises on the first call, then runs the current task, moves on when it finishes, and reports done after the last one. Returns whether it is still going. |
| `ExecTaskManager::unkfunc_02035bb8` | `0x0202392c` | Empties the manager: goes back to the first slot and clears all 16 task slots. |
| `ExecTaskManager::resister` | `0x02023940` | Puts a message-wait task into the given slot of the manager. |
| `ExecTask2::ExecTask2` | `0x02023948` | Creates the second kind of message-wait task, with flags cleared and the option to wait for all messages turned off. |
| `ExecTask2::~ExecTask2` | `0x02023958` | Destructor of the second kind of message-wait task; the listing shows the same body as the constructor. |
| `ExecTask2::execute` | `0x02023968` | Runs one frame of the second kind of message-wait task: sets up on the first call, then checks for the end of the message every frame, cleaning up and reporting finished when done. |
| `ExecTask2::exec` | `0x020239a4` | Each frame, checks whether the message has finished and if so marks the task as done. |
| `ExecTask2::isEnd` | `0x020239bc` | Tells whether the message has finished. In battle it can wait for every queued message or only the one being sent, depending on a setting; elsewhere it asks the normal message window. |
| `ExecTaskManager2::initialize` | `0x020239fc` | Sets up the second manager: empties its list, then lets the subclass register its tasks. |
| `ExecTaskManager2::terminate` | `0x02023a10` | Shuts the second manager down: lets the subclass clean up its tasks, then clears the flags. |
| `ExecTaskManager2::execute` | `0x02023a20` | Runs one frame of the second manager: initialises on first use, runs the current task, moves on when it finishes, and shuts down after the last one. Returns whether it is still going. |
| `ExecTaskManager2::reset` | `0x02023a88` | Empties the second manager: goes back to the first slot and clears all 16 task slots. |
| `ExecTaskManager2::resister` | `0x02023a9c` | Puts a task into the given slot of the second manager. |
