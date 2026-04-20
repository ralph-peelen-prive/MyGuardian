package app.guardian

class GuardianNative {

    companion object {
        init {
            System.loadLibrary("GuardianCore")
        }
    }

    private var nativeHandle: Long = 0

    external fun createManager(): Long
    external fun destroyManager(handle: Long)
    external fun updateState(
        handle: Long,
        level: Int,
        lat: Double,
        lon: Double
    )

    fun init() {
        nativeHandle = createManager()
    }

    fun release() {
        destroyManager(nativeHandle)
        nativeHandle = 0
    }

    fun setSafety(level: SafetyLevel, lat: Double, lon: Double) {
        updateState(nativeHandle, level.value, lat, lon)
    }

    external fun getHistory(handle: Long): List<GuardianEntry>

    fun getHistory(): List<GuardianEntry> {
    return getHistory(nativeHandle)
}
}
