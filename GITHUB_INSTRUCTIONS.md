# Publishing this project on GitHub

The report needs **two public links**, one that opens `numberTheory.c` and one that opens `graphTheory.c`,
and both must open **without logging in**.

## Before you upload
1. Do not change anything in `src/` after the screenshots were made. The code at the links must match the code in the screenshots.
2. Check that it builds: `gcc -Wall -Wextra -o project src/main.c src/numberTheory.c src/graphTheory.c`
   (you should see no output) and `./project` shows PASS everywhere.

## Option A: command line (recommended)
1. Create a free account at https://github.com and sign in.
2. Click **+ → New repository**. Name: `cse106-number-graph-theory`. Choose **Public**.
   Do **not** tick "Add a README" (you already have one). Click **Create repository**.
3. In a terminal, go to the project folder and run (replace `<username>`):

```bash
git init
git add .
git commit -m "CSE106 project: numberTheory and graphTheory libraries"
git branch -M main
git remote add origin https://github.com/<username>/cse106-number-graph-theory.git
git push -u origin main
```

(First time with git? Set your name once: `git config --global user.name "Md.Shahorial Al Mahin"` and
`git config --global user.email "you@example.com"`. GitHub asks you to sign in when you push; use a
Personal Access Token as the password if prompted, or sign in through the browser/GitHub Desktop.)

## Option B: web upload (no git needed)
1. Create the public repository as in step 2 above.
2. On the empty repository page click **uploading an existing file**.
3. Drag the **contents** of the project folder in (keep the `src`, `screenshots`, `submission`... folders; drag the folders themselves).
4. Click **Commit changes**.

## Option C: GitHub Gists (alternative the project allows)
Go to https://gist.github.com, choose **Public** ("Create public gist"), name the file `numberTheory.c`, paste the code, create it.
Repeat for `graphTheory.c`. Each gist URL is a link.

## Get the two links
1. Open the repository, click `src`, then `numberTheory.c`. Copy the address bar:
   `https://github.com/<username>/cse106-number-graph-theory/blob/main/src/numberTheory.c`
2. Do the same for `graphTheory.c`.
3. **Test both links** in a private/incognito window (not logged in). They must show the code.

## Put the links into the report
The report (Section 6, Code Links) still has two yellow placeholders. After you have the two links, send them
to Claude in the chat and it will put them into `submission/2026-260-2-202_CSE106_Report.pdf` without changing
anything else. Then upload exactly the two PDFs.

## Final submission check
- [ ] `submission/2026-260-2-202_CSE106_Report.pdf` and `..._UserManual.pdf` are the only two files uploaded
- [ ] date filled in and both links open in an incognito window
- [ ] code at the links is identical to `src/numberTheory.c` and `src/graphTheory.c`
