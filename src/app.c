/* Copyright (c) 2026 hors<horsicq@gmail.com>. SPDX-License-Identifier: MIT */
#include "app.h"

const xxfv_app cxpeviewer_app = {
    "CXPEViewer",
    "cxpeviewer",
    CXPEVIEWER_VERSION,
    "PE (Windows executable) viewer",
    "pe",
    "Pages: DOS header, DOS stub, Rich header, NT headers, data directories, sections,\n"
    "export directory, import descriptors, relocations, exceptions, TLS, load config,\n"
    "debug directory (CodeView/PDB), certificates, .NET CLI header and metadata,\n"
    "manifest, version info, overlay; and the generic pages (memory map, imports,\n"
    "exports, resources, strings, entropy, hashes, hex, disassembly, structures).\n"
    "A file that is not PE opens with the generic pages."};
