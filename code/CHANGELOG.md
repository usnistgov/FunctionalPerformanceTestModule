# Changelog

## - 2026-12-08
### Added
- Added capability for simple math functions (i.e. SUB, ADD...) in PERIODIC function declarations like '=PERIODIC(SUB(DATSp; 1)).
- Added more error reporting around opening files.
- Added XML table based mapping file import. Can edit in Excel and drop onto FPTM. 
- If mapping is loaded from BDS file can save as table with "Configuration Information->Export Mapping File".
- ## - 2026-12-14
- ### Added
- Modified multiple text outputs (use warnings, errors, status updates) for uniformity.
- Added math functions (ADD, DIV, MULT, SUB) to output functions, to support additional scripts
- Added capability to output to have GT or LT (and ><=) functions with a constant, i.e. ">= 0" (previously not used so not implemented)
- Confirmed compatability with VAVRH D23, Vent Zones D7, and Generic Thermal Zones D5 test scripts.