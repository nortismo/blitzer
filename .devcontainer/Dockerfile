# ESP-IDF toolchain, pinned so that every build uses the same compiler and SDK.
FROM espressif/idf:v5.5.7

# Tools for the PC tests, linting, the ticket preview, the schematic and the housing
# (OpenSCAD, and a virtual display for its pictures), see tools/check.sh.
RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        clang-format cmake cppcheck fonts-dejavu-core python3-pil python3-pip \
        libgl1-mesa-dri openscad xauth xvfb \
    && rm -rf /var/lib/apt/lists/*

# Not available as an Ubuntu package. Pinned, because another version may draw another picture.
RUN /usr/bin/python3 -m pip install --no-cache-dir --no-deps --break-system-packages schemdraw==0.23

# `idf.py` that works in any shell, including the non-interactive ones agents use,
# without sourcing export.sh first.
COPY idf.py /usr/local/bin/idf.py
RUN chmod 755 /usr/local/bin/idf.py

# Mount points for the named volumes. A new volume takes over this ownership.
RUN install -d -o ubuntu -g ubuntu /home/ubuntu/.claude /home/ubuntu/.config /home/ubuntu/.config/gh

# The ESP-IDF component manager writes here, even when building as non-root.
RUN install -d -o ubuntu -g ubuntu /opt/esp/root_managed_components
