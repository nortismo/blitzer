# ESP-IDF toolchain, pinned so that every build uses the same compiler and SDK.
FROM espressif/idf:v5.5.7

# `idf.py` that works in any shell, including the non-interactive ones agents use,
# without sourcing export.sh first.
COPY idf.py /usr/local/bin/idf.py
RUN chmod 755 /usr/local/bin/idf.py

# Mount points for the named volumes. A new volume takes over this ownership.
RUN install -d -o ubuntu -g ubuntu /home/ubuntu/.claude /home/ubuntu/.config /home/ubuntu/.config/gh

# The ESP-IDF component manager writes here, even when building as non-root.
RUN install -d -o ubuntu -g ubuntu /opt/esp/root_managed_components
