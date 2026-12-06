# Muffin, a small TUI file explorer written in C
![preview](readme-resources/preview.png)
## What can it do? 
- Go through your files and folders (obviously)
- Do so either with arrow keys OR HJKL if you hate yourself 
- Automatically highlights directories so you can  distinguish them easily from files
- Can open files for you*
###### *this behavior depends on xdg-open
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

Finally, press **Q** to exit the app

## Credits

- Ncurses library
- Linux manual
- Yeah, that's about it