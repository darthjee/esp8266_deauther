# The image of the `firmware_tests` CircleCI job, with the gcovr it installs.
# It is published for amd64 and arm64, so the platform is not pinned.
FROM cimg/base:2026.11

RUN sudo apt-get update && \
    sudo apt-get install -y --no-install-recommends gcovr && \
    sudo rm -rf /var/lib/apt/lists/*

# A new volume takes the owner of this folder, so the build can write to it.
RUN mkdir -p /home/circleci/project/tests/firmware/build

WORKDIR /home/circleci/project
