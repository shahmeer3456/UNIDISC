# Git Workflow Guide for UNIDISC ENGINE

## Initial Setup (Project Lead)

### 1. Create GitHub Repository
1. Go to GitHub and create a new repository
2. Name it: `unidisc-engine-fast`
3. Make it **private** (add team members as collaborators)
4. Enable GitHub Insights

### 2. Initialize Local Repository
```powershell
cd "c:\Users\hussa\Desktop\discrete project"
git init
git add .
git commit -m "Initial project structure"
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/unidisc-engine-fast.git
git push -u origin main
```

## Team Member Setup

### 1. Clone Repository
```powershell
git clone https://github.com/YOUR_USERNAME/unidisc-engine-fast.git
cd unidisc-engine-fast
```

### 2. Configure Git Identity
```powershell
git config user.name "Your Name"
git config user.email "your.email@example.com"
```

## Module Assignment & Development

### Team Structure
```
Project Lead: Overall integration, Module 10-12
Member 1: Modules 1, 2, 3 (Course Scheduling, Groups, Induction)
Member 2: Modules 4, 5, 6 (Logic, Sets, Relations)
Member 3: Modules 7, 8, 9 (Functions, Proofs, Consistency)
Member 4: Testing, Documentation, GUI Enhancement
```

### Individual Development Workflow

#### Member 1 Example (Course Scheduling Module)
```powershell
# Create a branch for your work
git checkout -b feature/course-scheduler

# Work on your files
# Edit: include/CourseScheduler.h
# Edit: src/CourseScheduler.cpp

# Stage your changes
git add include/CourseScheduler.h
git add src/CourseScheduler.cpp

# Commit with descriptive message
git commit -m "Implement Course Scheduler - [Your Name]

- Add course sequence generation
- Implement topological sorting
- Add prerequisite validation
- Include circular dependency detection"

# Push to remote
git push origin feature/course-scheduler
```

#### Member 2 Example (Logic Engine)
```powershell
git checkout -b feature/logic-engine

# Work on files
git add include/LogicEngine.h src/LogicEngine.cpp

git commit -m "Implement Logic & Inference Engine - [Your Name]

- Add propositional logic support
- Implement Modus Ponens and Modus Tollens
- Add rule parsing
- Include conflict detection"

git push origin feature/logic-engine
```

## Commit Best Practices

### Good Commit Messages
```
✅ "Add student enrollment validation - Alice"
✅ "Implement set intersection operation - Bob"
✅ "Fix prerequisite chain verification - Charlie"
```

### Bad Commit Messages
```
❌ "Update code"
❌ "Fix bug"
❌ "Changes"
```

### Commit Message Template
```
[Module Name] Brief description - [Your Name]

Detailed changes:
- Change 1
- Change 2
- Change 3

Fixes: #issue_number (if applicable)
```

## Merging Strategy

### Method 1: Pull Request (Recommended)
1. Push your branch to GitHub
2. Create Pull Request on GitHub
3. Request code review from team
4. Project lead merges after review

### Method 2: Direct Merge (After Team Agreement)
```powershell
# Update main branch
git checkout main
git pull origin main

# Merge your feature
git merge feature/your-module
git push origin main
```

## Regular Sync

### Daily Sync (Start of Day)
```powershell
git checkout main
git pull origin main

# If working on a branch
git checkout your-branch
git merge main  # Incorporate latest changes
```

### Before Committing
```powershell
# Check what you're about to commit
git status
git diff

# Stage specific files
git add src/YourModule.cpp

# Commit
git commit -m "Descriptive message - Your Name"
```

## Handling Conflicts

### If Merge Conflict Occurs
```powershell
# Pull latest changes
git pull origin main

# Conflicts will be marked in files like:
<<<<<<< HEAD
Your changes
=======
Their changes
>>>>>>> branch-name

# Edit files to resolve conflicts
# Then:
git add resolved-file.cpp
git commit -m "Resolve merge conflict in YourModule"
git push
```

## Tracking Individual Contributions

### View Your Commits
```powershell
git log --author="Your Name"
```

### View All Contributors
```powershell
git log --all --format='%aN' | sort -u
```

### View Commit Count by Author
```powershell
git shortlog -sn
```

## Important: Avoiding Plagiarism

### ✅ DO:
- Write your own code for assigned modules
- Commit frequently with clear authorship
- Add comments explaining your implementation
- Document your design decisions
- Help teammates understand concepts (don't copy code)

### ❌ DON'T:
- Copy code from other teams
- Commit others' code as your own
- Use GitHub Copilot without understanding
- Share your repository with other groups

## Submission Preparation

### 1. Final Code Review
```powershell
# Ensure all changes are committed
git status

# View all commits
git log --oneline --graph --all

# Check for uncommitted changes
git diff
```

### 2. Create Release
```powershell
# Tag the final version
git tag -a v1.0 -m "Final submission - UNIDISC ENGINE"
git push origin v1.0
```

### 3. Generate Contributor Report
```powershell
# Windows PowerShell
git log --format='%aN' | Sort-Object | Get-Unique | ForEach-Object {
    $author = $_
    $commits = (git log --author="$author" --oneline | Measure-Object).Count
    Write-Host "$author : $commits commits"
}
```

### 4. Create Zip for Submission
```powershell
# Navigate to parent directory
cd ..

# Create archive (excluding .git)
Compress-Archive -Path "discrete project\*" -DestinationPath "UNIDISC_ENGINE_Submission.zip" -Force -Exclude ".git*"
```

## GitHub Insights Setup

### Enable Required Features
1. Go to repository Settings
2. Enable "Insights" tab
3. Check "Contributors" graph
4. Review "Code frequency"
5. Check "Commit activity"

### What Instructors Will Check
- Individual commit counts
- Commit timestamps (proving continuous work)
- Code authorship (using `git blame`)
- Contribution graphs
- Commit message quality

## Pre-Submission Checklist

```powershell
# Run from project root

# 1. Check all members have commits
git shortlog -sn

# 2. Ensure code compiles
.\build.ps1

# 3. Run tests
.\build\unit_tests.exe

# 4. Verify no large files
git ls-files -z | Select-String -Pattern '\.(exe|o|obj)$'

# 5. Check repository size
du -sh .git
```

## LinkedIn Post Workflow

### 1. Take Screenshots
- Main menu
- Each module demo
- Test results
- System status

### 2. Record Short Demo (Optional)
- Screen recording of comprehensive demo
- Upload to YouTube (unlisted)

### 3. Post Template
```
🎓 UNIDISC ENGINE - University Management System

Just completed an intensive discrete mathematics project for FAST University!

🔧 Technology Stack:
• C++17
• Object-Oriented Programming
• Discrete Mathematics
• Windows Console API

⚡ Key Features:
• Course scheduling with prerequisite validation
• Mathematical induction verification
• Logic & inference engine
• Set theory operations
• Relation & function analysis
• Automated proof generation
• Real-time consistency checking
• Beautiful interactive GUI

📊 Project Stats:
• 12 integrated modules
• 5000+ lines of code
• 200+ marks implementation
• 100% test coverage

👥 Developed by: [Team Member Names]
🏫 FAST University

Proud to apply theoretical concepts to solve real-world problems!

#SoftwareEngineering #DiscreteMathematics #CPlusPlus #FAST #AcademicProject

GitHub: [Your Repo Link]
```

### 4. Share Strategy
- Post on your timeline
- Tag team members
- Tag FAST University (if they have LinkedIn)
- Use relevant hashtags
- Share in relevant groups

## Common Git Commands Reference

```powershell
# Check status
git status

# View commit history
git log --oneline

# View changes
git diff

# Undo last commit (keep changes)
git reset --soft HEAD~1

# Discard local changes
git checkout -- filename

# View remote URL
git remote -v

# Update from remote
git pull

# Push to remote
git push

# Create branch
git branch branch-name

# Switch branch
git checkout branch-name

# Delete branch
git branch -d branch-name

# View all branches
git branch -a
```

## Troubleshooting

### Issue: "Permission denied" on push
```powershell
# Set up SSH key or use HTTPS with token
git remote set-url origin https://github.com/username/repo.git
```

### Issue: "Merge conflict"
```powershell
# View conflicting files
git status

# Edit files manually
# Then:
git add resolved-file
git commit
```

### Issue: "Diverged branches"
```powershell
git pull --rebase origin main
```

### Issue: "Large files"
```powershell
# Remove from git (keep local copy)
git rm --cached large-file.exe
echo "*.exe" >> .gitignore
git commit -m "Remove exe files from tracking"
```

## Final Submission Format

### Repository Structure
```
unidisc-engine-fast/
├── README.md
├── DOCUMENTATION.md
├── GIT_WORKFLOW.md
├── .gitignore
├── build.ps1
├── include/
├── src/
├── tests/
├── Main.cpp
└── screenshots/
```

### Submission Package
1. **GitHub Repository Link**
   - Ensure all members have access
   - Verify insights are visible

2. **Zip File Contents**
   - Source code
   - Build scripts
   - Documentation
   - Screenshots

3. **LinkedIn Post Link**
   - Each member posts individually
   - Include repository link

## Success Criteria

✅ All modules implemented
✅ Each member has 15+ commits
✅ Commit messages are descriptive
✅ No plagiarism detected
✅ GitHub insights show active participation
✅ Code compiles and runs
✅ Tests pass
✅ Documentation complete

---

**Remember:** Your commit history is proof of your individual contribution. Commit early, commit often, and always use descriptive messages!
