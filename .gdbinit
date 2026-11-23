set breakpoint pending on

set print thread-events off
set debug threads off
set non-stop off

set listsize 30
set prompt => 
break Error.hpp:19
run
y
