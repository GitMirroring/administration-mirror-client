	location = /git { return 302 $request_uri/; }
	location /git/ {
		autoindex on;
		root /srv;
		location ~ ^/git(/.*/(info/refs|git-upload-pack)$) {
			gzip off;
			include fastcgi_params;
			fastcgi_pass unix:/run/fcgiwrap.socket;
			fastcgi_param SCRIPT_FILENAME /usr/lib/git-core/git-http-backend;
			fastcgi_param PATH_INFO $1;
			fastcgi_param GIT_HTTP_EXPORT_ALL true;
			fastcgi_param GIT_PROJECT_ROOT /srv/git;
			client_max_body_size 0;
			# fastcgi_read_timeout increase needed by emacs repos, https://savannah.nongnu.org/support/?110322
			fastcgi_read_timeout 120s;  # default 60s
		}
	}
