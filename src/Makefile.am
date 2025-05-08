# Copyright 2025 Bob Proulx
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.

bin_SCRIPTS = \
    git-repos-notify-catcher \
    git-repos-update-all \
    git-repos-updater \
    git-repos-updater-worker

EXTRA_DIST = \
    $(bin_SCRIPTS) \
    mirrorer.cron

nobase_sysconf_DATA = \
    nginx/sites-available/cgit.inc \
    nginx/sites-available/git \
    nginx/sites-available/gitweb.inc \
    nginx/sites-available/git-http.inc
