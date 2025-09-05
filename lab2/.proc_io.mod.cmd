savedcmd_/home/andrey/repo_module5/lab2/proc_io.mod := printf '%s\n'   proc_io.o | awk '!x[$$0]++ { print("/home/andrey/repo_module5/lab2/"$$0) }' > /home/andrey/repo_module5/lab2/proc_io.mod
