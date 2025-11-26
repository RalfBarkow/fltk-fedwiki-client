# IMPLEMENTATION_PLAN.md  
## Project: FLTK-based Federated Wiki Fat Client

---

## 1. Summary

We will implement a **desktop “fat client” for Federated Wiki** using **C++ + FLTK**, speaking the existing FedWiki **HTTP/JSON API**.

The client will:

- Render lineups of FedWiki pages as columns.
- Allow basic navigation and editing.
- Optionally support offline work via local caching and queued sync.

This plan assumes:

- An existing Node/Ruby Federated Wiki server is available.
- We treat the FLTK client as an **alternative UI** using the same JSON protocol as the browser client.

---

## 2. Scope

### 2.1 In Scope

- Cross-platform **desktop UI** built with FLTK (Linux + macOS; Windows as “nice to have”).
- HTTP/JSON integration with a FedWiki server:
  - Fetch pages.
  - Push edits.
- Core FedWiki operations:
  - Display a lineup of pages.
  - Open/fork pages.
  - Edit page story items (text & basic blocks).
  - Save to server, with visible feedback.
- Minimal, pragmatic **offline caching**:
  - Local read cache.
  - Simple pending write queue.
- Developer tooling:
  - Build system (CMake or similar).
  - Automated tests where practical.
  - Nix flake/devShell (optional but strongly desired).

### 2.2 Out of Scope (for initial implementation)

- Full parity with all browser-based plugins and item types.
- Advanced visualization plugins (e.g. graphs, maps).
- Rich media editing (video, large image workflows).
- Full multi-farm federation UI (beyond opening pages by URL and following links).

These may be added in future iterations.

---

## 3. Stakeholders & Repositories

- **Primary Stakeholder:** Ralf / rgb (desktop client user, integrator with DMX & GT).
- **Upstream Reference:** Ward Cunningham & Federated Wiki community.
- **Code Repositories (expected):**
  - `fltk-fedwiki-client` (new repo, C++/FLTK).
  - Existing `fedwiki` / `wiki-server` repos for protocol reference.

---

## 4. Requirements

### 4.1 Functional Requirements

1. **Connect to FedWiki server**
   - Configure base URL (e.g. `http://localhost:3000`, remote farm).
   - Test connectivity and show status in the UI.

2. **Fetch & display pages**
   - Load a page by slug.
   - Render the title and story items vertically as a **column**.
   - Support multiple pages side-by-side as a **lineup**.

3. **Navigation & lineup operations**
   - Clicking links opens a new page/column in the lineup.
   - Close a column.
   - Scroll horizontally if lineup exceeds window width.

4. **Editing**
   - Edit text items in-place.
   - Add/remove text items.
   - Reorder items within a page (drag-and-drop or move-up / move-down buttons).

5. **Saving**
   - Save button / auto-save on edit.
   - Show success/failure notifications.
   - Handle basic conflict conditions (page changed on server).

6. **Offline behavior**
   - If server is unreachable:
     - Allow editing of cached pages.
     - Queue edits locally.
   - When connection returns:
     - Attempt to replay queued edits.
     - Prompt user if conflicts occur.

### 4.2 Non-Functional Requirements

- **Performance:** UI should remain responsive with 5–10 columns and typical story lengths.
- **Portability:** Should build on Linux and macOS; avoid platform-specific APIs where possible.
- **Maintainability:** Clear modular architecture (networking, data model, UI separated).
- **Observability:** Log HTTP requests/responses and error states.

---

## 5. Architecture Overview

### 5.1 High-Level Components

- **Core**
  - `WikiClientApp` – application entry, main loop, global configuration.
  - `WikiSession` – current server URL, auth (if needed), active lineup.

- **Networking**
  - `HttpClient` – thin wrapper over libcurl (or similar).
  - `WikiApi` – FedWiki-specific API calls:
    - `getPage(site, slug)`
    - `putPage(site, slug, pageJson)`
    - Optional: `listPages`, `search`.

- **Data Model**
  - `WikiPage` – title, slug, journal, story (list of `StoryItem`).
  - `StoryItem` – type (`paragraph`, `image`, `code`, etc.), text/content, metadata.
  - `Lineup` – ordered collection of `WikiPage` instances.

- **Persistence**
  - `LocalStore` – simple file-based store:
    - Cached page JSON by (site, slug).
    - Queue of pending edits.

- **UI (FLTK)**
  - `LineupView` – container for multiple `PageColumnView`s.
  - `PageColumnView` – renders one `WikiPage`.
  - `StoryItemWidget` – per-item control (text editor, etc.).
  - `StatusBar` – connectivity, save state, offline indicator.

- **Sync Manager**
  - `SyncQueue` – list of pending edits.
  - `SyncWorker` – periodic attempt to sync when online.

---

## 6. Work Packages

### WP0 – Project Skeleton & Tooling

**Goal:** Get a minimal FLTK C++ project compiling and running.

**Tasks:**
- [ ] Create `fltk-fedwiki-client` repository.
- [ ] Add build system (CMake recommended).
- [ ] Add FLTK as dependency (pkg-config, submodule, or system package).
- [ ] Implement a “Hello FedWiki” window:
  - Main window with a menu bar and status bar.
- [ ] Add basic logging infrastructure.
- [ ] (Optional but recommended) Add Nix flake and devShell:
  - Provide `cmake`, `ninja`, `gcc/clang`, `fltk`, `libcurl`, `catch2` (or similar).

**Exit criteria:** `main` opens a simple FLTK window on Linux/macOS using a single build command.

---

### WP1 – Protocol & Data Model

**Goal:** Understand the FedWiki JSON protocol and implement basic data structures.

**Tasks:**
- [ ] Document the specific FedWiki endpoints to use (GET/PUT for pages).
- [ ] Choose JSON library (e.g. nlohmann/json).
- [ ] Define `WikiPage` struct/class:
  - title, slug, journal (entries), story (items).
- [ ] Define `StoryItem` class with polymorphic or tagged-union structure for item types.
- [ ] Implement `WikiApi`:
  - `getPage(baseUrl, slug) -> WikiPage`
  - `putPage(baseUrl, WikiPage) -> result`
- [ ] Add unit tests with mock responses for parsing/serialization.

**Exit criteria:** Standalone tests can fetch a real page (or mock) and round-trip JSON for basic text items.

---

### WP2 – Minimal Read-Only Client

**Goal:** Display a single page as a column.

**Tasks:**
- [ ] Implement `PageColumnView` that:
  - Shows page title.
  - Lists story items as read-only widgets (start with simple paragraphs).
- [ ] Implement a toolbar/menu to:
  - Open a page by slug (input dialog).
- [ ] Integrate `WikiApi`:
  - Fetch page JSON from actual server.
  - Map to `WikiPage` and render.

**Exit criteria:** User can open **one** page by slug from a FedWiki server and see it rendered as a column.

---

### WP3 – Lineup & Navigation

**Goal:** Support multiple pages as a lineup and basic navigation via links.

**Tasks:**
- [ ] Implement `Lineup` model (ordered list of `WikiPage`).
- [ ] Implement `LineupView`:
  - Layout multiple `PageColumnView`s horizontally.
  - Provide scrolling if columns exceed window width.
- [ ] Implement link handling:
  - Recognize links in text items (e.g. `[[Some Page]]`).
  - When clicked, fetch & append that page as a new column.
- [ ] Add ability to close a column and re-layout.

**Exit criteria:** User can start from one page, click links to open more pages, and close columns.

---

### WP4 – Editing & Save

**Goal:** Allow basic text editing and saving back to the server.

**Tasks:**
- [ ] Extend `StoryItemWidget` to support editable text.
- [ ] Add controls for:
  - Add text item.
  - Delete text item.
  - Move item up/down.
- [ ] Add “Save” action:
  - Construct updated `WikiPage` JSON.
  - Call `putPage`.
  - Show success/failure in status bar.
- [ ] Handle simple change-tracking:
  - Track “dirty” pages (edited but not saved).
  - Visual indicator (e.g. an asterisk in title bar or a colored header).

**Exit criteria:** User can edit a text-based FedWiki page, save it, and see changes reflected in a browser client.

---

### WP5 – Offline Cache & Sync

**Goal:** Support lightweight offline workflows.

**Tasks:**
- [ ] Implement `LocalStore`:
  - Cache last successful JSON for pages in a local directory (e.g. per-site structure).
  - Provide APIs like `loadCachedPage(slug)` and `saveCachedPage(page)`.
- [ ] Implement connectivity check:
  - Ping server or inspect HTTP error codes.
  - Update status bar (Online / Offline).
- [ ] Implement `SyncQueue`:
  - When offline (or save fails due to network error), enqueue “intended PUT” (page and timestamp).
  - Serialize queue to disk.
- [ ] Implement `SyncWorker`:
  - On reconnect, attempt to replay queue.
  - If a conflict is detected:
    - Mark the page as “conflicted”.
    - Provide a UI to open both local and server versions.

**Exit criteria:** User can:
- Edit while offline.
- Close and reopen the client.
- When connection returns, queued edits are attempted and reflected on the server.

---

### WP6 – Packaging & Distribution

**Goal:** Make the client easy to build and run.

**Tasks:**
- [ ] Finalize CMake configuration for release and debug builds.
- [ ] Add Nix flake:
  - `defaultPackage` for the built client.
  - `devShell` for development.
- [ ] Provide platform-specific build instructions in `README.md`:
  - Linux (Nix and non-Nix).
  - macOS (Homebrew + CMake, or Nix).

**Exit criteria:** A new developer can clone the repo and build/run the app with 2–3 commands.

---

### WP7 – Documentation & Citation Integration

**Goal:** Produce documentation that can be cited and integrated with your wider ecosystem.

**Tasks:**
- [ ] Write `ARCHITECTURE.md`:
  - High-level architecture drawing.
  - Component responsibilities.
- [ ] Write `FEDWIKI_PROTOCOL_NOTES.md`:
  - Which endpoints / JSON structures are used.
  - Any deviations or assumptions.
- [ ] Prepare a FedWiki page:
  - “FLTK FedWiki Fat Client” (or similar title).
  - Describe:
    - Motivation (fat client vs browser).
    - Architecture outline.
    - Relationship to existing FedWiki and FLTK citations.
    - Status: experimental desktop client, open source.
- [ ] Include suggested citations for:
  - Federated Wiki (Wired article, Ward’s docs).
  - FLTK toolkit.
  - The FLTK client itself (as a repo + “personal communication” where appropriate).

**Exit criteria:** The project can be referenced in your academic/GT/DMX work as a documented implementation, with clear pointers for readers.

---

## 7. Milestones & Timeline (Relative)

- **M1 – Skeleton & Protocol** (WP0 + WP1)
  - Minimal FLTK app.
  - Can fetch & parse a page.
- **M2 – Read-Only Lineup** (WP2 + WP3)
  - Multi-column lineup.
  - Link-based navigation.
- **M3 – Read/Write Client** (WP4)
  - Editing and saving text pages to server.
- **M4 – Offline Support** (WP5)
  - Basic caching and queued sync.
- **M5 – Packaged & Documented** (WP6 + WP7)
  - Nix flake, build instructions, architecture docs, FedWiki page.

---

## 8. Risks & Mitigations

- **Risk:** FedWiki API differences between servers / versions.
  - *Mitigation:* Start with a single well-known baseline server; add configuration and feature flags as needed.
- **Risk:** FLTK UX feels “clunky” vs browser.
  - *Mitigation:* Focus on fast iteration; keep layout and interactions simple; use keyboard shortcuts.
- **Risk:** Offline sync conflicts become complex.
  - *Mitigation:* Start with simplest behavior (last-write-wins + conflict flagging) and rely on FedWiki’s refactoring ethos to resolve manually.

---

## 9. Future Work (Beyond This Plan)

- Additional story item types (images, graphs, plugins).
- Integration with your GT environment (e.g. introspecting the local cache, visualizing lineups).
- Visual overlays for “aspects” / Solo-like views within the client.
- Multi-farm browsing UI (farm lists, neighborhood views, roster integration).
