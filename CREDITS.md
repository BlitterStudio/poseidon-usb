# Credits

This standalone repository is packaging and porting work around the
AROS-licensed Poseidon source. It should always preserve the original project
credits.

## Original Author

Poseidon was originally written by Chris Hodges. The imported Trident source
and catalog text identify Chris Hodges as author and copyright holder for the
2002-2009 Trident code.

The imported `src/LEGAL` file records Chris Hodges providing the Poseidon
sources and related files in the AROS repository under the AROS Public License,
dated 2009-08-26.

## AROS And Open-Source Release

The public source used here comes from the AROS development tree. Credit goes
to the AROS development team and contributors for integrating, maintaining, and
publishing Poseidon in AROS under the AROS Public License.

The Power2People campaign documented the AROS port and AROS Public License
release of Poseidon. The campaign page lists Chris Hodges as developer, AROS as
the platform, and the project as completed:

<https://power2people.org/projects/poseidon/>

Credit also goes to the Power2People donors and organizers who funded and
coordinated that release effort.

## Translations And Assets

- Trident catalog sources are imported from the AROS translation team Trident
  repository recorded in `upstream/aros.json`.
- Trident's built-in Mason icon list artwork is credited in the imported
  catalog sources as courtesy of Martin Merz.
- The generated Workbench `Trident.info` icon is built from sources imported
  from the AROS Gorilla icon set.
- The generated default PSD icon is built from source files imported with the
  AROS Trident source tree.

## Standalone Repository Work

This repo adds standalone extraction, OS3 build scripts, Docker-based build
entry points, package layout work, compatibility glue, and upstream-sync
tooling. Those additions do not replace the original Poseidon, AROS, or asset
credits above.

Additional third-party acknowledgements imported from AROS are kept in
`ACKNOWLEDGEMENTS`.
