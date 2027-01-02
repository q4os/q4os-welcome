# Q4OS Welcome Screen

The window that greets a new user of Q4OS and offers the first steps.

- `trinity/` - the program for the Trinity desktop (TQt)
- `plasma/` - the program for the Plasma desktop (Qt 5)
- `shared/` - code used by both
- `common/` - icon, pictures and translations

## Building

On Q4OS, in this folder:

```
sudo apt install build-essential
sudo apt build-dep ./
dpkg-buildpackage -b -uc -us
```

The packages are created in the parent folder.

## License

GNU GPL version 3 with additional terms, see [NOTICE](NOTICE) and [LICENSE](LICENSE). Parts of other authors are listed in [debian/copyright](debian/copyright).
