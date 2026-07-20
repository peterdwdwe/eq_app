# Aurora EQ - GitHub Actions Auto-Build Guide

## 🚀 Automatic Builds with GitHub Actions

Your VST equalizer plugin now automatically builds on every push and creates release packages when you tag a version!

## 📋 Build Workflow

### Triggered On:
- ✅ **Push to `main` or `develop`** - Automatic build
- ✅ **Pull requests** - Build validation
- ✅ **Manual trigger** - Workflow dispatch
- ✅ **Version tags** (v*.*.*)** - Creates release with binaries

### Supported Platforms:
- **Windows** - VST3 plugin (.vst3)
- **macOS** - VST3 & AU plugins (.vst3, .component)
- **Linux** - VST3 plugin (.vst3)

## 📦 Getting the Plugin Binary

### Option 1: Download from GitHub Actions (After Push)

1. Go to your repository: `https://github.com/peterdwdwe/eq_app`
2. Click **Actions** tab
3. Select the latest workflow run
4. Under **Artifacts**, download:
   - `Aurora-EQ-Windows` (for DAW on Windows)
   - `Aurora-EQ-macOS` (for DAW on macOS)
   - `Aurora-EQ-Linux` (for DAW on Linux)

### Option 2: Create Release with Binaries

When you're ready to release, create a version tag:

```bash
cd Desktop/AuroraEQ
git tag v1.0.0
git push origin v1.0.0
```

This will:
1. ✅ Build plugin for all platforms
2. ✅ Run all tests
3. ✅ Create GitHub Release
4. ✅ Upload binaries as release assets
5. ✅ Generate release notes

Then download from: `https://github.com/peterdwdwe/eq_app/releases`

## 🎯 Installation After Download

### Windows
```bash
# Extract Aurora-EQ-Windows.zip
# Copy Aurora EQ.vst3 to:
C:\Program Files\Common Files\VST3\
```

### macOS
```bash
# Extract Aurora-EQ-macOS.zip

# For VST3:
cp "Aurora EQ.vst3" ~/Library/Audio/Plug-Ins/VST3/

# For AU (if included):
cp -r "Aurora EQ.component" ~/Library/Audio/Plug-Ins/Components/
```

### Linux
```bash
# Extract Aurora-EQ-Linux.zip
mkdir -p ~/.vst3
cp Aurora\ EQ.vst3 ~/.vst3/
```

## 🔄 Workflow Files

### `.github/workflows/build.yml`
- Builds on push to main/develop
- Runs unit tests
- Generates artifacts
- Multi-platform builds (Windows, macOS, Linux)
- Automatic release creation on version tags

### `.github/workflows/release.yml`
- Triggered on version tags (v*.*.*)
- Creates GitHub Release
- Generates release notes
- Uploads all platform binaries

## 🔧 Customizing the Build

Edit `.github/workflows/build.yml`:

```yaml
# Change build configuration
- DCMAKE_BUILD_TYPE=Release    # Change to Debug for debug builds

# Modify CMake generator
-G "Visual Studio 17 2022"     # Windows generator
-G "Xcode"                      # macOS generator  
-G "Unix Makefiles"             # Linux generator
```

## 📊 What Each Job Does

### Windows Build
1. Installs Visual Studio compiler
2. Runs CMake configuration
3. Builds with Visual Studio 2022
4. Compresses VST3 binary
5. Uploads as artifact

### macOS Build
1. Installs Apple development tools
2. Configures Xcode generator
3. Builds AU and VST3 formats
4. Code signs plugins (optional)
5. Creates installer package

### Linux Build
1. Installs build dependencies
2. Configures Unix Makefiles
3. Builds VST3 binary
4. Strips debug symbols
5. Creates distributable

## 🚦 Build Status

Check build status on your repository:
- **Passing** ✅ - Ready to download
- **Failing** ❌ - Check logs in Actions tab

## 📝 Version Tagging

Create releases with semver format:

```bash
# Major version bump
git tag v2.0.0
git push origin v2.0.0

# Minor version bump  
git tag v1.1.0
git push origin v1.1.0

# Patch version bump
git tag v1.0.1
git push origin v1.0.1
```

## 🎁 Release Assets

When you create a version tag, GitHub Release includes:
- `Aurora-EQ-Windows.zip` - Windows VST3
- `Aurora-EQ-macOS.zip` - macOS VST3 & AU
- `Aurora-EQ-Linux.zip` - Linux VST3
- Source code (zip & tar.gz)

## 🐛 Troubleshooting

### Build Failing on Windows
- Check Visual Studio 2022 is available
- Verify CMake version >= 3.22

### Build Failing on macOS
- Update Xcode: `xcode-select --install`
- Check macOS version >= 10.13

### Build Failing on Linux
- Install dependencies: See `build.yml`
- Verify GCC/Clang version >= 9

## ✅ Next Steps

1. **Make changes** to source code
2. **Push to GitHub** - Automatic build triggers
3. **Download artifact** from Actions
4. **Test in DAW** - Open plugin in your host
5. **Tag version** - Create release when ready

## 📖 More Info

- [GitHub Actions Docs](https://docs.github.com/en/actions)
- [JUCE Plugin Format](https://juce.com/)
- [VST3 Specification](https://www.steinberg.net/vst3/)

---

**Your plugin builds automatically. That's it!** 🎉
