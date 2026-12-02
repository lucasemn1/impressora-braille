import os

Import("env")


def load_dotenv(path):
    values = {}

    if not os.path.isfile(path):
        return values

    with open(path, encoding="utf-8") as handle:
        for line in handle:
            line = line.strip()

            if not line or line.startswith("#") or "=" not in line:
                continue

            key, _, value = line.partition("=")
            value = value.strip()

            if len(value) >= 2 and value[0] == value[-1] and value[0] in "\"'":
                value = value[1:-1]

            values[key.strip()] = value

    return values


dotenv = load_dotenv(os.path.join(env["PROJECT_DIR"], ".env"))


def setting(key):
    return dotenv.get(key, os.environ.get(key, ""))


ssid = setting("WIFI_SSID")

env.Append(CPPDEFINES=[
    ("WIFI_SSID", env.StringifyMacro(ssid)),
    ("WIFI_PASSWORD", env.StringifyMacro(setting("WIFI_PASSWORD"))),
])

print("Wi-Fi: %s" % ("modo AP (WIFI_SSID vazio)" if not ssid else "rede '%s'" % ssid))
