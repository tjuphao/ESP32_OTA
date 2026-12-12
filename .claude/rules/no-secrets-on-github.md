# Never put Wi-Fi details or passwords on GitHub

The real Wi-Fi name, Wi-Fi password and OTA password belong only in `include/secrets.h`, which git ignores. Anything that is committed or pushed must use these default values instead:

```c
#define WIFI_SSID     "your-wifi-name"
#define WIFI_PASSWORD "your-wifi-password"
#define OTA_PASSWORD  "choose-an-ota-password"
```

- Never commit `include/secrets.h`, never use `git add -f` on it, and never remove it from `.gitignore`.
- Do not replace the real values inside `include/secrets.h`: the board needs them. The version for GitHub is `include/secrets.example.h`, which must always contain the default values above.
- Never commit compiled firmware (`.pio/`, `*.bin`, `*.elf`): the real values are stored inside it.
- This also applies to the README, comments, logs, screenshots, commit messages, issues and pull requests.

Before every commit and every push:

1. Run `git check-ignore include/secrets.h`. It must print the path.
2. Run `git ls-files include/secrets.h .pio`. It must print nothing.
3. Review the changes being committed, and for a push all commits not yet pushed, for real Wi-Fi names or passwords. Replace any with the default values.

If a real value is already in a commit, stop and tell the user before pushing. Replacing it in a new commit is not enough, because it stays in the git history. If it was already pushed, tell the user to change that password.
