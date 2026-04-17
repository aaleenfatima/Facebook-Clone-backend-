# Facebook Social Media Simulator (C++)

A C++ console-based social media simulation that models core Facebook functionalities including users, pages, posts, comments, likes, memories, and timelines.

## Features

- **User & Page Management** – Create and manage user profiles and pages
- **Friends & Likes** – Add friends, like pages, and view liked content
- **Posts & Comments** – Create posts, add comments, and view post interactions
- **Timeline** – View chronological posts from users and pages
- **Home Feed** – See latest posts from friends and liked pages
- **Memories** – View and share past posts from same day, different year
- **Activities** – Post with feelings, thoughts, celebrations, etc.
- **File Loading** – Load all data from external text files

## File Structure

| File | Description |
|------|-------------|
| `Users.txt` | User ID, first name, last name |
| `Pages.txt` | Page ID, title |
| `link.txt` | Friend and page like relationships |
| `phase2.txt` | Post data with likes |
| `comments.txt` | Comments on posts |
| `activities.txt` | Activity/feeling attachments to posts |

## Key Classes

- `User` – Profile with friends, liked pages, timeline
- `Page` – Page profile with timeline
- `Post` – Content with likes and comments
- `Memory` – Shared past post (inherits from Post)
- `Comment` – User replies on posts
- `Activity` – Feeling/thinking/celebrating status
- `Controller` – Main driver for data loading and execution

## Sample Commands (Simulated)

- Set current user
- View friend list / liked pages / timeline
- Like a post and view liked list
- Add comments to posts
- View home feed
- See and share memories

## Requirements

- C++11 or higher
- Standard Library (iostream, fstream, ctime, chrono)

## How to Run

1. Compile: `g++ -std=c++11 project.cpp -o social_sim`
2. Run: `./social_sim`
3. Ensure all `.txt` data files are in the same directory

