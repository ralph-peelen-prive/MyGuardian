package app.guardian

data class GuardianEntry(
    val level: SafetyLevel,
    val latitude: Double,
    val longitude: Double,
    val timestampMillis: Long // Unix epoch millis
)
