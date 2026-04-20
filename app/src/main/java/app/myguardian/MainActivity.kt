package app.guardian

import androidx.appcompat.app.AppCompatActivity
import android.os.Bundle
import android.widget.Toast

class MainActivity : AppCompatActivity() {

    private lateinit var guardianNative: GuardianNative

    companion object {
        init {
            System.loadLibrary("GuardianCore")
        }
    }

    external fun nativeHello(): String

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)

        Toast.makeText(this, nativeHello(), Toast.LENGTH_SHORT).show()

        guardianNative = GuardianNative()
        guardianNative.init()

        safetyNative.setSafety(SafetyLevel.SAFE, 52.37, 4.89)
        safetyNative.setSafety(SafetyLevel.LESS_SAFE, 52.38, 4.90)
        safetyNative.setSafety(SafetyLevel.UNSAFE, 52.39, 4.91)
        
        val history = guardianNative.getHistory()

        for (entry in history) {
            Log.d(
                "Safety",
                "${entry.level} @ ${entry.latitude}, ${entry.longitude} " +
                "at ${entry.timestampMillis}"
            )
        }

        // Test
        guardianNative.setSafety(
            SafetyLevel.SAFE,
            52.3702,
            4.8952
        )
    }

    override fun onDestroy() {
        super.onDestroy()
        guardianNative.release()
    }
}
