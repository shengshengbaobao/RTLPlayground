# Web UI asset compression

The build creates a minified copy of `html/` and embeds the resulting assets
in the firmware image. Source files remain unchanged.

## Build pipeline

The Makefile collects HTML, SVG, CSS and ICO files from `html/` and JavaScript
files from `html/*.js`. It writes the minified output to
`$(BUILDDIR)/html_min/`. `tools/minify.py` processes the applicable non-JavaScript
assets and copies binary assets. `tools/rjsmin.py` processes JavaScript.

The `fileadder` tool uses its `-z` option to gzip the minified files, generate
`html_data.c` and `html_data.h`, and embed the same assets in the firmware
image. The Web server sends compressed static assets with
`Content-Encoding: gzip`. JSON API responses are generated separately and are
not compressed by this pipeline. The server does not negotiate a separate
uncompressed asset in the current implementation.

The current source tree produces seven assets in the minified directory,
including `index.html`, `login.html`, `favicon.ico`, `app.js`, `acl.js`,
`dot1x.js` and `sfp.js`. The asset list and sizes may change as the interface evolves. A build
requires each embedded file to fit the file table's 16-bit length field and the
complete data block to fit its allocated Flash area.

## Checking assets

Run the regular build for the selected device. To prepare only the minified
assets, use `make MACHINE=<target> html_min` and inspect the `html_min` directory
under that build's output directory. A browser test against the device or an
authenticated HTTP download can verify its served resources. Decompress gzip
responses before comparing them with the minified files.

The local HTTP simulator serves source assets and does not exercise the
firmware's Flash embedding and gzip serving path.
