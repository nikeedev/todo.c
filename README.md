# todo.c

## Building from source: Linux

Dependencies:
* sqlite3
* posix libs (should be pre-installed with most linux distributions, but you never know)

```bash
$ make todo
$ ./todo
 [1] Do the home chores
 [3] Do more home chores
 [34] Calm down, it is weekend
```

Append this program to your $PATH equivalent (e.g. ```fish_add_path($HOME/dev/todo.c/todo)```)

Here is a small UX walkthrough, it will be roughly like this, but it will be obviously done changes to make it more informative and sleek:
```
$ todo
 [1] Do the home chores
 [3] Do more home chores
 [34] Calm down, it is weekend
```

```
$ todo 3
Do more home chores
  29. October 2026

  Your mom has noticed you haven't done any home chores for the past 54 days...maybe it is time?
```
 
```
$ todo done 34
Marked task 34 as done.
```

```
$ todo list
 [1] Do the home chores
 [3] Do more home chores

Done:
 [34] Calm down, it is weekend
```


