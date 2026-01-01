const std = @import("std");

const Day = struct {
    num: u8,
    name: []const u8,
    exe: *std.Build.Step.Compile,
};

fn dayLessThan(_: void, a: Day, b: Day) bool {
    return a.num < b.num;
}

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    const requested_day = b.option(u8, "day", "Run only this day (1-25). Defaults to all that exist.");

    // Shared helpers live in src/root.zig and can be imported as `@import(\"aoc\")`.
    const shared = b.addModule("aoc", .{
        .root_source_file = b.path("src/root.zig"),
        .target = target,
    });

    const dir_path = "src/days";
    var days = std.ArrayList(Day).empty;
    defer days.deinit(b.allocator);

    var dir_opt: ?std.fs.Dir = std.fs.cwd().openDir(dir_path, .{ .iterate = true }) catch |err| switch (err) {
        error.FileNotFound => null,
        else => @panic(@errorName(err)),
    };

    if (dir_opt) |*dir| {
        defer dir.close();
        var it = dir.iterate();
        while (it.next() catch |err| @panic(@errorName(err))) |entry| {
            if (entry.kind != .file) continue;
            if (!std.mem.startsWith(u8, entry.name, "day")) continue;
            if (!std.mem.endsWith(u8, entry.name, ".zig")) continue;

            const num_slice = entry.name[3 .. entry.name.len - 4];
            if (num_slice.len == 0) continue;

            const day_num = std.fmt.parseUnsigned(u8, num_slice, 10) catch continue;
            if (day_num == 0 or day_num > 25) continue;

            // Skip duplicates to keep step names unique.
            var seen = false;
            for (days.items) |d| {
                if (d.num == day_num) {
                    seen = true;
                    break;
                }
            }
            if (seen) continue;

            const exe_name = std.fmt.allocPrint(b.allocator, "day{d:0>2}", .{day_num}) catch @panic("OOM");
            const source_path = std.fmt.allocPrint(b.allocator, "{s}/{s}", .{ dir_path, entry.name }) catch @panic("OOM");

            const exe = b.addExecutable(.{
                .name = exe_name,
                .root_module = b.createModule(.{
                    .root_source_file = b.path(source_path),
                    .target = target,
                    .optimize = optimize,
                    .imports = &.{
                        .{ .name = "aoc", .module = shared },
                    },
                }),
            });
            b.installArtifact(exe);

            days.append(b.allocator, .{ .num = day_num, .name = exe_name, .exe = exe }) catch @panic("OOM");
        }
    }

    std.sort.heap(Day, days.items, {}, dayLessThan);

    const run_step = b.step("run", "Run AoC solutions (all or one via -Dday=N)");
    var requested_found = false;

    for (days.items) |day| {
        const run_cmd = b.addRunArtifact(day.exe);
        if (b.args) |args| run_cmd.addArgs(args);

        const step_name = std.fmt.allocPrint(b.allocator, "run-{s}", .{day.name}) catch @panic("OOM");
        const desc = std.fmt.allocPrint(b.allocator, "Run solution for {s}", .{day.name}) catch @panic("OOM");
        const day_step = b.step(step_name, desc);
        day_step.dependOn(&run_cmd.step);

        if (requested_day) |r| {
            if (r == day.num) {
                requested_found = true;
                run_step.dependOn(&run_cmd.step);
            }
        } else {
            run_step.dependOn(&run_cmd.step);
        }
    }

    if (requested_day) |r| {
        if (!requested_found) {
            const msg = std.fmt.allocPrint(b.allocator, "No solution for day {d:0>2} found under {s}. Add {s}/day{d:0>2}.zig or choose another day.", .{ r, dir_path, dir_path, r }) catch @panic("OOM");
            @panic(msg);
        }
    }

    // Keep a simple test step for shared helpers.
    const lib_tests = b.addTest(.{
        .root_module = b.createModule(.{
            .root_source_file = b.path("src/root.zig"),
            .target = target,
            .optimize = optimize,
        }),
    });
    const test_step = b.step("test", "Run shared helper tests");
    test_step.dependOn(&b.addRunArtifact(lib_tests).step);
}
