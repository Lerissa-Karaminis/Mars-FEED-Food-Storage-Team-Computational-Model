# Mars-FEED-Food-Storage-Team-Computational-Model
Hello everyone, and welcome to our shared GitHub repository! This is where all of our code for the computational model will live.

## IMPORTANT!:
### File Structure:
The main files will live in the 'src' (source) folder. Here we will house the main run file, along with any other helper files and functions.

Tests will belong to the 'Test' folder. Here we can run any additional tests and experiments without messing with the main file. These can be run separately, but configuration will look different depending on your computers' operating system and your chosen IDE.

Do NOT make any manual changes to .project, .cproject, .gitignore, or anything in the .settings folder.

### Major Changes:
For anyone planning on making major changes to the main run file, please make a git branch so that the file is preserved. This acts as a fail safe in case any changes you make break the code, then we can always then rollback the code to the previous version. (This is only really applicable once we have a decently working run file).


## Setting Up GitHub:
I have written a small guide to help everyone get set up and make sure they can access the repository successfully.

### Step 1: Cloning A Repository: 
The process for cloning, setting up and accessing a GitHub repository is different depending on the code editor you're using. 

E.g. Eclipse, VS Code, IntelliJ IDEA and other development apps have different interfaces and setup procedures. 

The easiest way is to look up a tutorial on how to clone a GitHub repository using your chosen app.

I would recommend VS Code if you're unsure what to use, it's the easiest to set up.


### Step 2: Testing Your Repository Setup: 
To test that the repository has been connected correctly, open the RepoTest.cpp file in the Test folder and write a print line. Then stage and commit the changes.

Open the repository in GitHub and check the file in your browser to confirm that the changes have been updated. 


## Helpful Conventions:
In case someone has never worked in a shared code base, here are some helpful things to know.

1. A commit message should be short but descriptive of the changes you are submitting to the repo; that way if we need to rollback or check any previous commits, its easy to skim over and find the right one. For this project, since all of our names start with a different letter, it will be very helpful if you write your first initial before the rest of the commit message (e.g. "L - This is my commit message"). That way everyone can easily see that this commit was submitted by Lerissa (L).


2. When working across multiple files you'll see all the altered pages in your unstaged changes. This does not mean that you have to always stage and commit everything to the repo at once. You can select only the files you want to commit, stage them, and commit. 


3. Try to group code logically, so variables used in the same block should be declared together before use, this makes reading others' code much easier.


4. When commenting throughout the code, programmers each have a preferred style, and there isn't a right or wrong way to comment. Though, comments should be short and helpful, try to avoid commenting on every line so the files aren't exceedingly long and complicated. I tend to avoid in-line commenting all together because it makes things difficult to read, but thats up to personal preference.


If anyone needs any help please let me know, i'd be happy to help :)

