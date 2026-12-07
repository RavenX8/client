#pragma once
// Bounds for the motion tables a motion index picks from. A server's
// SET_MOTION carries the id another player (or an NPC's AI data) asked for,
// and the tables are plain arrays: an id past one read past it, which can
// crash every client in view. The index is a plain int so the packet's
// uint16_t is checked before it can turn negative in a short.

/// True when index names one of a table's count rows (a table not loaded has none).
inline bool motion_index_ok(int index, int count) { return index >= 0 && index < count; }

/// cells[index], or 0 (an empty slot) outside the count cells.
template <class T>
T motion_slot(const T* cells, int count, int index) {
  return motion_index_ok( index, count ) ? cells[index] : T();
}

/// TYPE_MOTION's file motion for an action and weapon column (FILE_MOTION),
/// or 0, as an empty cell, outside the table.
inline int motion_file(int* const* rows, int row_count, int col_count, int action, int weapon) {
  return motion_index_ok( action, row_count ) ? motion_slot( rows[action], col_count, weapon ) : 0;
}
