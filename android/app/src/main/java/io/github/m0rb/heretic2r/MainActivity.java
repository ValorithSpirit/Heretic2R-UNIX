package io.github.m0rb.heretic2r;

import android.app.Activity;
import android.os.Bundle;
import android.view.Gravity;
import android.widget.TextView;

public class MainActivity extends Activity {
    static {
        System.loadLibrary("porttest");
    }

    private native String getNativeStatus();

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        TextView message = new TextView(this);
        message.setGravity(Gravity.CENTER);
        message.setTextSize(20);
        message.setText(getNativeStatus());
        setContentView(message);
    }
}
