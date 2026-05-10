a simple LD_AUDIT library for the job of rejecting anything loaded by LD_PRELOAD

this works because LD_AUDIT takes precedence over LD_PRELOAD and gets loaded first
