# Muffin, a small TUI file explorer written in C
![preview](readme-resources/preview.png)
# THIS IS THE V2 README! TERRA REVIEWERS LOOKING FOR V1 YOU CAN FIND IT [HERE](https://github.com/azazel-261/Muffin/tree/v1)
## What can it do? 
- Go through your files and folders (obviously)
- Do so either with arrow keys OR HJKL if you hate yourself 
- Automatically highlights files so you can  distinguish them easily from files
- Can open files for you*
- Can copy, cut, and paste files anywhere you want 'em
- Can delete files 
- Allows you quickly enter your own desired path instead of navigating to it via directories
###### *this behavior depends on xdg-open

## Why did i do it?
~~Cause i hate myself enough to code in C~~

In all seriousness, i really wanted to make something using C, to get a closer feel for memory management, that even C++ (my main language) doesn't really give you, and interfacing with the system and the hardware much closer than some other languages ever allow you to

It was a very cool experience, well worth it in my opinion 

## Setup / Installation
### Prerequisites: 
Regardless of whether you want to get the executable or build it yourself, you're going to need the ncurses and form dynamic libraries 
#### Arch: `sudo pacman -S ncurses`
#### Ubuntu / Debian: `sudo apt install libncursesw6 libformw6`
#### Fedora / RHEL / AlmaLinux / Rocky: `sudo dnf install ncurses-libs`
#### Alpine Linux: `sudo apk add libformw libncursesw`

### (Optional) xdg-open
If you want to have the app to automatically open the files it comes across, you'll need to install xdg-utils, using one of the commands below, depending on your distro
#### Arch: `sudo pacman -S xdg-utils`
#### Ubuntu / Debian: `sudo apt install xdg-utils`
#### Fedora / RHEL / AlmaLinux / Rocky: `sudo dnf install xdg-utils`
#### Alpine Linux: `sudo apk add xdg-utils`

### Acquiring the executable
You can simply grab an executable from the [Releases](https://github.com/azazel-261/Muffin/releases) page or
### Build from source
Start by cloning the repository: 

`git clone https://github.com/azazel-261/Muffin && cd Muffin`

Init a CMake build with 

`cmake -S . -B build`

`cd build`

Finally, build with 

`cmake --build .`

## Usage 
### Launching
Launch the app by simply typing `./Muffin` (or whatever you named it) in your installation
### Navigation 
Use **Up** and **Down** arrow keys (Or **K** and **J** respectively) to go up and down the item list

Press **Left** arrow (or **H**) to go to the parent directory

Press **Right** arrow (or **L**) to open the selected directory or file

Press **Enter** to start entering an arbitrary path to open. Press again to open the directory you entered. If the directory wasn't found, press **Left** (or **H**) to return to root directory

### Managing files

Press **C** to mark a file for copying or **X** to mark a file for moving

Press **Z** to unmark all marked files

Press **V** to move all files marked for moving and copy all files marked for copying into the current directory  

### Misc

Press **?** to open a help menu that displays these keybinds

Finally, press **Q** to exit the app

## Credits

- Ncurses library
- Linux manual
- Yeah, that's about it