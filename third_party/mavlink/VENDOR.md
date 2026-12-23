# Vendored MAVLink C headers

Source: https://github.com/mavlink/c_library_v2
Snapshot commit: `15be055e2cf48cc707555fc7bd16bfc676d2adff`

Header-only generated MAVLink v2 library, vendor-trimmed to the dialects
required by `#include <mavlink.h>` from `ardupilotmega/`:

- root headers (`checksum.h`, `mavlink_helpers.h`, `mavlink_types.h`, `protocol.h`, ...)
- `ardupilotmega`, `common`, `csAirLink`, `cubepilot`, `icarous`,
  `loweheiser`, `minimal`, `standard`, `uAvionix`

`ardupilotmega.h` includes `common`, `uAvionix`, `icarous`, `loweheiser`,
`cubepilot`, `csAirLink`; `common.h` includes `standard`, which includes
`minimal`. Other dialects from the upstream repo are intentionally omitted.

To update, take the corresponding files from the upstream commit above (or
regenerate with `pymavlink`/`mavgen`) and keep this dependency closure intact.
