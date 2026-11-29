<?php

/**
 * @file
 *  Domain Views plugin that caches views on a per domain basis.
 *  This is necessary for views that filter on "current domain"
 *  (ex. SELECT * FROM {node} WHERE domain_source = current_domain)
 *  otherwise "current domain" will be cached.
 *
 * Code by bleen16
 * @link http://drupal.org/user/77375
 * @link http://drupal.org/node/782208
 */

/**
 * Cache plugin that provides caching on a per domain basis.
 */
class domain_views_plugin_cache_time extends views_plugin_cache_time {

  /**
   * Overrides views_plugin_cache_time::summary_title().
   */
  function summary_title() {
    return t('@summary (Per Domain)', array('@summary' => parent::summary_title()));
  }

  /**
   * Overrides views_plugin_cache::get_cache_key().
   *
   * Core builds both the results and the output cache keys from this data.
   * Adding the current domain gives each domain its own cache entries.
   */
  public function get_cache_key($key_data = array()) {
    $domain = domain_get_domain();
    $key_data['domain'] = isset($domain['domain_id']) ? $domain['domain_id'] : NULL;
    return parent::get_cache_key($key_data);
  }

}
