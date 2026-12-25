# library

A CLI tool that acts as a manager for small home libraries.

![Screenshot](screenshot.png)

## Motivation

I wanted a way to sort all of my papers I downloaded and stored from multiple sources, most with cryptic filenames like "199708311420.pdf" (???)

Similar to Plex for movies, this tool serves as a way to organize all of my digital papers into a single database, complete with metadata and notes.

_**Planned Feature**_: It can also act as a unified gateway to retrieve papers from multiple sources, such as arXiv and PubMed.

## Usage

Invoke the tool with the `lib` command.

## Installation

### Platform Support

1. Linux (Fully supported, release binaries available.)
2. MacOS (Compiles and builds, no release binaries.)

_**Windows is not supported! While we work on a Windows version, try using WSL2 or a Linux VM.**_

### Required Libraries

- `ncurses`

> Installed by default on MacOS and most Linux distros.

- `pugixml`

> Install using the package manager of your choice.

### Release Binaries (Linux Only)

1. Download the latest release from the [releases page](https://github.com/sohiearth/library/releases).
2. Run the following commands in your terminal:

```bash
./lib-linux

```

### Building from Source

1. Clone the repo using `git clone https://github.com/sohiearth/library lib` (Use the `lib` directory to prevent conflicts with MacOS)
2. `cd` into the cloned directory.
3. `cmake -B build`
4. `cmake --build build`

## Planned Features

- [x] Adding papers to the library
- [x] Removing papers from the library
- [x] Adding and opening local files as papers
- [x] Retrieving papers from online providers
- [x] Retrieving metadata from online providers
- [ ] Extracting metadata from local files
- [ ] A more organized local filesystem for local papers
- [ ] Duplication detection
- [ ] Searching by metadata parameter
- [ ] Searching by keywords
- [ ] Collections for separating papers into groups
- [ ] Reading progress, bookmarks, and per-page notes
- [ ] Exporting papers and metadata to BibTeX
- [ ] Notes database, both per-paper and global
- [ ] Searching for papers
- [ ] Sorting papers
- [ ] Statistics page
- [ ] Command line interface for all features
- [ ] More online providers for retrieving papers and metadata
- [ ] Cloud syncing for library and notes database (unclear if this will be implemented)

## Acknowledgements

- [pugixml](https://pugixml.org/) - XML parsing library
- [ncurses](https://invisible-island.net/ncurses/) - Terminal UI library
- arXiv - Thank you to arXiv for use of its open access interoperability.
