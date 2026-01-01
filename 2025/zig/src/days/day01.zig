const std = @import("std");
const input = @embedFile("input/day01.txt");

pub fn main() !void {
    for (input) |byte| {
        std.debug.print("{c}", .{byte});
    }
}
