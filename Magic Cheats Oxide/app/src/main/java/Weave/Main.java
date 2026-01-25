package Weave;

import Weave.menu.Menu;
import Weave.menu.WeaveButton;
import Weave.menu.WeaveCheckBox;
import Weave.menu.WeaveColorPicker;
import Weave.menu.WeaveInput;
import Weave.menu.WeaveSeekBar;
import Weave.menu.WeaveSeekBarFloat;
import android.Manifest;
import android.app.Activity;
import android.content.Context;
import android.content.pm.PackageManager;
import android.graphics.Color;
import android.os.Build;
import android.os.Handler;
import android.util.Log;
import android.widget.Toast;
import Weave.menu.WeaveSpinner;

public class Main {
    protected static Context context;

    private static native String[] getFeatures();
    public static native String getTitleName();
    public static native String getTiled();
    public static native void Callback(int featureid, boolean check, int value, float value2, String valuestr, int red, int green, int blue);
    public static void start(final Context context) {
        Toast.makeText(context, "ВНИМАНИЕ! WARNING! Подпишись на телеграм канал MagicCheats, ссылка: t.me/MagicCheats, иначе антибан не активируется и получишь блокировку.  |   Subscribe to the MagicCheats telegram channel, link: t.me/MagicCheats, otherwise the antiban will not be activated and you will get a block.", Toast.LENGTH_LONG).show();
        Toast.makeText(context, "ВНИМАНИЕ! WARNING! Подпишись на телеграм канал MagicCheats, ссылка: t.me/MagicCheats, иначе антибан не активируется и получишь блокировку.  |   Subscribe to the MagicCheats telegram channel, link: t.me/MagicCheats, otherwise the antiban will not be activated and you will get a block.", Toast.LENGTH_LONG).show();
        Toast.makeText(context, "ВНИМАНИЕ! WARNING! Подпишись на телеграм канал MagicCheats, ссылка: t.me/MagicCheats, иначе антибан не активируется и получишь блокировку.  |   Subscribe to the MagicCheats telegram channel, link: t.me/MagicCheats, otherwise the antiban will not be activated and you will get a block.", Toast.LENGTH_LONG).show();
        Toast.makeText(context, "ВНИМАНИЕ! WARNING! Подпишись на телеграм канал MagicCheats, ссылка: t.me/MagicCheats, иначе антибан не активируется и получишь блокировку.  |   Subscribe to the MagicCheats telegram channel, link: t.me/MagicCheats, otherwise the antiban will not be activated and you will get a block.", Toast.LENGTH_LONG).show();
        Toast.makeText(context, "ВНИМАНИЕ! WARNING! Подпишись на телеграм канал MagicCheats, ссылка: t.me/MagicCheats, иначе антибан не активируется и получишь блокировку.  |   Subscribe to the MagicCheats telegram channel, link: t.me/MagicCheats, otherwise the antiban will not be activated and you will get a block.", Toast.LENGTH_LONG).show();
        Toast.makeText(context, "ВНИМАНИЕ! WARNING! Подпишись на телеграм канал MagicCheats, ссылка: t.me/MagicCheats, иначе антибан не активируется и получишь блокировку.  |   Subscribe to the MagicCheats telegram channel, link: t.me/MagicCheats, otherwise the antiban will not be activated and you will get a block.", Toast.LENGTH_LONG).show();
        
        Toast.makeText(context, "ВНИМАНИЕ! WARNING! Подпишись на телеграм канал MagicCheats, ссылка: t.me/MagicCheats, иначе антибан не активируется и получишь блокировку.  |   Subscribe to the MagicCheats telegram channel, link: t.me/MagicCheats, otherwise the antiban will not be activated and you will get a block.", Toast.LENGTH_LONG).show();
        
        Toast.makeText(context, "ВНИМАНИЕ! WARNING! Подпишись на телеграм канал MagicCheats, ссылка: t.me/MagicCheats, иначе антибан не активируется и получишь блокировку.  |   Subscribe to the MagicCheats telegram channel, link: t.me/MagicCheats, otherwise the antiban will not be activated and you will get a block.", Toast.LENGTH_LONG).show();
        
        
        Main.context = context;
        if (Build.VERSION.SDK_INT >= 23) {
            if (context.checkSelfPermission(Manifest.permission.READ_EXTERNAL_STORAGE) == PackageManager.PERMISSION_DENIED
                || context.checkSelfPermission(Manifest.permission.WRITE_EXTERNAL_STORAGE) == PackageManager.PERMISSION_DENIED) {
                ((Activity) context).requestPermissions(new String[] {Manifest.permission.READ_EXTERNAL_STORAGE, Manifest.permission.WRITE_EXTERNAL_STORAGE}, 1000);
                init(context);
            }
            else {
                init(context);
            }
        }
        else {
            init(context);
        }
    }

    public static void init(final Context context) {
        Handler handler = new Handler();
        handler.postDelayed(new Runnable() {
                @Override
                public void run() {
                    
                    System.loadLibrary("magic");
                    try {
                        new Main().CreateMenu(context);
                    } catch(Exception e) {
                        Toast.makeText(context, Log.getStackTraceString(e), Toast.LENGTH_LONG).show();
                    }
                }
            }, 3000);
    }

    public Integer parseInt(String tok) {
        return Integer.parseInt(tok);
    }

    public final void CreateMenu(final Context context) {
        Main.context = context;

        final Menu menu = new Menu(context);
        final String[] features = getFeatures();

        for (final String feature: features) {
            final String[] split = feature.split("_");
            final String token = split[0];
            switch (token) {
                case "page":
                    menu.newPage(split[1], split[2], split[3].split(","));
                    break;
                case "block":
                    menu.newBox(parseInt(split[1]), parseInt(split[2]), split[3].split(","));
                    break;
                case "title":
                    menu.newTitle(parseInt(split[1]), split[2]);
                    break;
                case "checkbox":
                    menu.newCheckBox(parseInt(split[1]), split[2], new WeaveCheckBox.Callback() {
                            public void onChanged(boolean check) {
                                Callback(parseInt(split[3]), check, 0, 0.0f, "", 0, 0, 0);
                            }
                        });
                    break;
                case "button":
                    menu.newButton(parseInt(split[1]), split[2], new WeaveButton.Callback() {
                            public void onClick() {
                                Callback(parseInt(split[3]), false, 0, 0.0f, "", 0, 0, 0);
                            }
                        });
                    break;
                case "input":
                    menu.newInput(parseInt(split[1]), split[2], new WeaveInput.Callback() {
                            public void onPut(String t) {
                                Callback(parseInt(split[3]), false, 0, 0.0f, t, 0, 0, 0);
                            }
                        });
                    break;
                case "slider":
                    menu.newSlider(parseInt(split[1]), split[2], parseInt(split[3]), parseInt(split[4]), new WeaveSeekBar.Callback () {
                            public void onChange(int value) {
                                Callback(parseInt(split[5]), false, value, 0.0f, "", 0, 0, 0);
                            }
                        });
                    break;
                case "sliderfloat":
                    menu.newSliderFloat(parseInt(split[1]), split[2], Float.parseFloat(split[3]), Float.parseFloat(split[4]), new WeaveSeekBarFloat.Callback () {
                            public void onChange(float value) {
                                Callback(parseInt(split[5]), false, 0, value, "", 0, 0, 0);
                            }
                        });
                    break;
                case "color":
                    menu.newColor(parseInt(split[1]), split[2], new WeaveColorPicker.Callback() {
                            public void onPick(int c) {
                                Callback(parseInt(split[3]), false, 0, 0, "", Color.red(c), Color.green(c), Color.blue(c));
                            }
                        });
                    break;
                case "spinner":
                    menu.newSpinner(parseInt(split[1]), split[2].split(","), new WeaveSpinner.Callback() {
                            public void onPut(String t, int idx) {
                                Callback(parseInt(split[3]), false, idx, 0.0f, t, 0, 0, 0);
                            }
                        });
                    break;
            }
        }

        menu.initSettings();
        menu.showPage(0, 0);
    }
}


