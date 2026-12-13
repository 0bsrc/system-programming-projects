# How to improve the program

- Bug with "--invalidated": Replacing flags with "--invalidated" means a user passing the literal string --invalidated gets silently hidden (indices method applied to the rust version of the program is far better)
- Two small C habits to sharpen: errno is 0 when argc == 1 (no libc call failed), so strerror(errno) prints Success
- In the For Loop the middle iteration (i < strlen(argument)) repeats itself everytime, meaning the strlen() function counts the length of the string everytime. It would be better using this: for(size_t i = 0; argument[i] != '\0'; ++i)
Or creating a variable len (above the for loop) and then assign the length of the string once.
